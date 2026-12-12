-- cpu.vhd: Simple 8-bit CPU (BrainFuck interpreter)
-- Copyright (C) 2026 Brno University of Technology,
--                    Faculty of Information Technology
-- Author: Michal Jáger <xjagerm00>
--
library ieee;
use ieee.std_logic_1164.all;
use ieee.std_logic_arith.all;
use ieee.std_logic_unsigned.all;

-- ----------------------------------------------------------------------------
--                        Entity declaration
-- ----------------------------------------------------------------------------
entity cpu is
 port (
   CLK   : in std_logic;  -- hodinovy signal
   RESET : in std_logic;  -- asynchronni reset procesoru
   EN    : in std_logic;  -- povoleni cinnosti procesoru
 
   -- synchronni pamet RAM
   DATA_ADDR  : out std_logic_vector(12 downto 0); -- adresa do pameti
   DATA_WDATA : out std_logic_vector(7 downto 0); -- mem[DATA_ADDR] <- DATA_WDATA pokud DATA_EN='1'
   DATA_RDATA : in std_logic_vector(7 downto 0);  -- DATA_RDATA <- ram[DATA_ADDR] pokud DATA_EN='1'
   DATA_RDWR  : out std_logic;                    -- cteni (1) / zapis (0)
   DATA_EN    : out std_logic;                    -- povoleni cinnosti
   
   -- vstupni port
   IN_DATA   : in std_logic_vector(7 downto 0);   -- IN_DATA <- stav klavesnice pokud IN_VLD='1' a IN_REQ='1'
   IN_VLD    : in std_logic;                      -- data platna
   IN_REQ    : out std_logic;                     -- pozadavek na vstup data
   
   -- vystupni port
   OUT_DATA : out  std_logic_vector(7 downto 0);  -- zapisovana data
   OUT_BUSY : in std_logic;                       -- LCD je zaneprazdnen (1), nelze zapisovat
   OUT_INV  : out std_logic;                      -- pozadavek na aktivaci inverzniho zobrazeni (1)
   OUT_WE   : out std_logic;                      -- LCD <- OUT_DATA pokud OUT_WE='1' a OUT_BUSY='0'

   -- stavove signaly
   READY    : out std_logic;                      -- hodnota 1 znamena, ze byl procesor inicializovan
   DONE     : out std_logic                       -- hodnota 1 znamena, ze procesor ukoncil vykonavani programu (narazil na instrukci halt)
 );
end cpu;


-- ----------------------------------------------------------------------------
--                      Architecture declaration
-- ----------------------------------------------------------------------------
architecture behavioral of cpu is
  --signaly PC
  signal pc_reg : std_logic_vector(12 downto 0); --vystup z PC
  signal pc_inc : std_logic;
  signal pc_dec : std_logic;
  signal pc_ld : std_logic;
  signal pc_rst : std_logic;

  --signaly CNT
  signal cnt_inc : std_logic;
  signal cnt_dec : std_logic;
  signal cnt_rst : std_logic;
  signal cnt_out : std_logic_vector(12 downto 0);
  signal cnt_zero : std_logic;

  --signaly PTR
  signal ptr_inc : std_logic;
  signal ptr_dec : std_logic;
  signal ptr_rst : std_logic;
  signal ptr_out : std_logic_vector(12 downto 0);

  --signaly RAS
  type shift_reg is array (0 to 15) of std_logic_vector(12 downto 0);
  signal ras_reg : shift_reg;
  signal ras_top : std_logic_vector(12 downto 0);
  signal ras_push : std_logic;
  signal ras_pop : std_logic;
  signal ras_rst : std_logic;

  --signaly MX
  signal mx1 : std_logic;
  signal mx2 : std_logic_vector(1 downto 0);

  --signal dec
  type t_inst is (
    I_PTR_INC,
    I_PTR_DEC,
    I_VAL_INC,
    I_VAL_DEC,
    I_WHILE_S,
    I_WHILE_E,
    I_DOWHILE_S,
    I_DOWHILE_E,
    I_PUT,
    I_GET,
    I_HALT,
    I_NOP
  );
  signal dec : t_inst;

  --FSM
  type t_state is (
    -- Start a inicializacia (hladanie '@')
    S_IDLE,
    S_INIT_READ,
    S_INIT_CHECK,

    -- Zakladny cyklus procesora
    S_FETCH,
    S_DECODE,

    -- Jednotaktove instrukcie ('>', '<', komentar, '@')
    S_PTR_INC,
    S_PTR_DEC,
    S_NOP,
    S_HALT,

    -- Uprava hodnoty bunky ('+', '-')
    S_VAL_INC_READ,
    S_VAL_INC_WRITE,
    S_VAL_DEC_READ,
    S_VAL_DEC_WRITE,

    -- Vstup a vystup ('.', ',')
    S_PUT_READ,
    S_PUT_WAIT,
    S_GET_WAIT,
    S_GET_WRITE,

    -- Cykly ('(', '[', ']', ')')
    S_DOWHILE_S_INC,
    S_DOWHILE_S_PUSH,
    S_WHILE_S_READ,
    S_WHILE_S_CHECK,
    S_WHILE_SKIP_READ,
    S_WHILE_SKIP_CHECK,
    S_WHILE_SKIP_TEST,
    S_LOOP_E_READ,
    S_LOOP_E_CHECK
  );
  signal actstate : t_state;
  signal nextstate : t_state;
 


  

begin

  DATA_ADDR <= ptr_out when mx1 = '0' else pc_reg; --MX1
  
  with mx2 select       --MX2
    DATA_WDATA <= IN_DATA when "00", 
    DATA_RDATA - 1  when "01", 
    DATA_RDATA + 1 when "10",
    (others => '0') when others;
  
    OUT_DATA <= DATA_RDATA;
  
  -- decoder
  with DATA_RDATA select 
    dec <= I_PTR_INC when X"3E",
    I_PTR_DEC when X"3C",
    I_VAL_INC when X"2B",
    I_VAL_DEC when X"2D",
    I_WHILE_S when X"5B",
    I_WHILE_E when X"5D",
    I_DOWHILE_S when X"28",
    I_DOWHILE_E when X"29",
    I_PUT when X"2E",
    I_GET when X"2C",
    I_HALT when X"40",
    I_NOP when others;





  pc_proc: process (CLK, RESET) --PC
  begin
    if RESET = '1' then
      pc_reg <= (others => '0');
    elsif rising_edge(CLK) then
      if pc_rst = '1' then
        pc_reg <= (others => '0');
      elsif pc_ld = '1' then
        pc_reg <= ras_top;
      elsif pc_inc = '1' then
        pc_reg <= pc_reg + 1;
      elsif pc_dec = '1' then
        pc_reg <= pc_reg - 1;
      end if;
    end if;   
  end process;

  cnt_proc: process (CLK, RESET) --CNT
  begin
    if RESET = '1' then
      cnt_out <= (others=> '0');
    elsif rising_edge(CLK) then
      if cnt_rst = '1' then
        cnt_out <= (others => '0');
      elsif cnt_inc = '1' then
        cnt_out <= cnt_out + 1;
      elsif cnt_dec = '1' then
        cnt_out <= cnt_out - 1;
      end if;
    end if;
  end process;

  cnt_zero <= '1' when cnt_out = 0 else '0'; --komparator =0 pre CNT
  
  ptr_proc: process (CLK, RESET) -- PTR
  begin
    if RESET = '1' then
      ptr_out <= (others => '0');
    elsif rising_edge(CLK) then
      if ptr_rst = '1' then
        ptr_out <= (others => '0');
      elsif ptr_inc = '1' then
        ptr_out <= ptr_out + 1;
      elsif ptr_dec = '1' then
        ptr_out <= ptr_out - 1;
      end if;
    end if;
  end process;

  ras_top <= ras_reg(0);

  ras_proc: process (CLK, RESET) --RAS
  begin
    if RESET = '1' then
      ras_reg <= (others => (others => '0'));
    elsif rising_edge(CLK) then
      if ras_rst = '1' then
        ras_reg <= (others => (others => '0'));      
      elsif ras_push = '1' then
        ras_reg(0) <= pc_reg;
        ras_reg (1 to 15) <= ras_reg (0 to 14);
      elsif ras_pop = '1' then
        ras_reg(0 to 14) <= ras_reg(1 to 15);
        ras_reg (15) <= (others => '0');
      end if;
    end if;
  end process;

  fsm_state_proc: process (CLK, RESET)
  begin
    if RESET = '1' then
      actstate <= S_IDLE; 
    elsif rising_edge(CLK) then
      if EN = '1' then
        actstate <= nextstate;
      end if;
    end if;

  end process;

  fsm_proc: process (actstate, EN, dec, DATA_RDATA, cnt_zero, IN_VLD, OUT_BUSY)
  begin
    -- prvotne nulovanie vsetkych vystupov
    cnt_inc <= '0';
    cnt_dec <= '0';
    cnt_rst <= '0';

    ptr_inc <= '0';
    ptr_dec <= '0';
    ptr_rst <= '0';

    ras_pop <= '0';
    ras_push <= '0';
    ras_rst <= '0';
    
    pc_inc <= '0';
    pc_dec <= '0';
    pc_ld <= '0';
    pc_rst <= '0';
    
    mx1  <= '0';
    mx2 <= "00";

    IN_REQ <= '0';
    OUT_WE <= '0';
    OUT_INV <= '0';
    
    READY <= '1';
    DONE <= '0';
    
    DATA_RDWR <= '0';
    DATA_EN <= '0';
    
    nextstate <= actstate;

    case actstate is
      when S_IDLE =>
        READY <= '0';
        if EN = '1' then
          nextstate <= S_INIT_READ;
        end if;
      
      when S_INIT_READ =>
        READY <= '0';
        DATA_RDWR <= '1';
        DATA_EN <= '1';
        nextstate <= S_INIT_CHECK;
      
      when S_INIT_CHECK =>
        READY <= '0';
        ptr_inc <= '1';
        if dec = I_HALT then
          nextstate <= S_FETCH;
        else
          nextstate <= S_INIT_READ;
        end if;
      
      when S_FETCH =>
        mx1 <= '1';
        DATA_EN <= '1';
        DATA_RDWR <= '1';
        nextstate <= S_DECODE;

      when S_DECODE =>
        case dec is
          when I_PTR_INC =>       -- '>'
            nextstate <= S_PTR_INC;

          when I_PTR_DEC =>       -- '<'
            nextstate <= S_PTR_DEC;

          when I_VAL_INC =>       -- '+'
            nextstate <= S_VAL_INC_READ;

          when I_VAL_DEC =>       -- '-'
            nextstate <= S_VAL_DEC_READ;

          when I_PUT =>           -- '.'
            nextstate <= S_PUT_READ;

          when I_GET =>           -- ','
            nextstate <= S_GET_WAIT;

          when I_WHILE_S =>       -- '['
            nextstate <= S_WHILE_S_READ;

          when I_WHILE_E =>       -- ']'
            nextstate <= S_LOOP_E_READ;

          when I_DOWHILE_S =>     -- '('
            nextstate <= S_DOWHILE_S_INC;

          when I_DOWHILE_E =>     -- ')'
            nextstate <= S_LOOP_E_READ;

          when I_HALT =>          -- '@'
            nextstate <= S_HALT;

          when others =>          -- komentare (I_NOP)
            nextstate <= S_NOP;
        end case; 
      
      -- EXECUTE
      when S_PTR_INC =>
        ptr_inc <= '1';
        pc_inc <= '1';
        nextstate <= S_FETCH;
      
      when S_PTR_DEC =>
        ptr_dec <= '1';
        pc_inc <= '1';
        nextstate <= S_FETCH;
      
      when S_VAL_INC_READ =>
        mx1 <= '0';
        DATA_RDWR <= '1';
        data_EN <= '1';
        nextstate <= S_VAL_INC_WRITE;
      
      when S_VAL_INC_WRITE =>
        DATA_RDWR <= '0';
        DATA_EN <= '1';
        mx1 <= '0';
        mx2 <= "10";
        nextstate <= S_FETCH;
        pc_inc <= '1';

      when S_VAL_DEC_READ =>
        mx1 <= '0';
        DATA_RDWR <= '1';
        data_EN <= '1';
        nextstate <= S_VAL_DEC_WRITE;
      
      when S_VAL_DEC_WRITE =>
        DATA_RDWR <= '0';
        DATA_EN <= '1';
        mx1 <= '0';
        mx2 <= "01";
        nextstate <= S_FETCH;
        pc_inc <= '1';
      
      when S_PUT_READ =>
      DATA_RDWR <= '1';
      DATA_EN <= '1';
      mx1 <= '0';
      nextstate <= S_PUT_WAIT;
      
      when S_PUT_WAIT =>
        DATA_RDWR <= '1';
        DATA_EN <= '1';
        mx1 <= '0';
        if OUT_BUSY = '0' then
          OUT_WE <= '1';
          OUT_INV <= '0';
          pc_inc <= '1';
          nextstate <= S_FETCH;
        end if;
      
      when S_GET_WAIT =>
        IN_REQ <= '1';
        if IN_VLD = '1' then
          nextstate <= S_GET_WRITE;
        else
          nextstate <= S_GET_WAIT;
        end if;
      
      when S_GET_WRITE =>
        IN_REQ <= '1';
        DATA_RDWR <= '0';
        DATA_EN <= '1';
        mx1 <= '0';
        mx2 <= "00";
        pc_inc <= '1';
        nextstate <= S_FETCH;
      
      when S_HALT =>
        DONE <= '1';
      
      when S_NOP =>
        pc_inc <= '1';
        nextstate <= S_FETCH;
      
      when S_DOWHILE_S_INC =>
        pc_inc <= '1';
        nextstate <= S_DOWHILE_S_PUSH;

      when S_DOWHILE_S_PUSH =>
        ras_push <= '1';
        nextstate <= S_FETCH;

      when S_LOOP_E_READ =>
        mx1 <= '0';
        DATA_EN <= '1';
        DATA_RDWR <= '1';
        nextstate <= S_LOOP_E_CHECK;
      
      when S_LOOP_E_CHECK =>
        if DATA_RDATA = x"00" then
          ras_pop <= '1';
          pc_inc <= '1';
          nextstate <= S_FETCH;
        else
          pc_ld <= '1';
          nextstate <= S_FETCH;
        end if;
      
      when S_WHILE_S_READ =>
        mx1 <= '0';
        DATA_EN <= '1';
        DATA_RDWR <= '1';
        nextstate <= S_WHILE_S_CHECK;
      
      when S_WHILE_S_CHECK =>
        if DATA_RDATA /= x"00" then
          pc_inc <= '1';
          nextstate <= S_DOWHILE_S_PUSH;
        else
          cnt_inc <= '1';
          pc_inc <= '1';
          nextstate <= S_WHILE_SKIP_READ;
        end if;
      
      when S_WHILE_SKIP_READ =>
        mx1 <= '1';
        DATA_RDWR <= '1';
        DATA_EN <= '1';
        nextstate <= S_WHILE_SKIP_CHECK;
      
      when S_WHILE_SKIP_CHECK =>
        pc_inc <= '1';
        if dec = I_WHILE_S then
          cnt_inc <= '1';
          nextstate <= S_WHILE_SKIP_TEST;
        elsif dec = I_WHILE_E then
          cnt_dec <= '1';
          nextstate <= S_WHILE_SKIP_TEST;
        else
          nextstate <= S_WHILE_SKIP_READ;
        end if;
        
      when S_WHILE_SKIP_TEST =>
        if cnt_zero = '1' then
          nextstate <= S_FETCH;
        else
          nextstate <= S_WHILE_SKIP_READ;
        end if;
        
      when others =>
        null;
    end case;
  end process;

end behavioral;