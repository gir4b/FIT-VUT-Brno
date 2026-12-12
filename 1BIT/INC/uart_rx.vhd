-- uart_rx.vhd: UART controller - receiving (RX) side
-- Author: gir4b

library ieee;
use ieee.std_logic_1164.all;
use ieee.std_logic_unsigned.all;



-- Entity declaration (DO NOT ALTER THIS PART!)
entity UART_RX is
    port(
        CLK      : in std_logic;
        RST      : in std_logic;
        DIN      : in std_logic;
        DOUT     : out std_logic_vector(7 downto 0);
        DOUT_VLD : out std_logic
    );
end entity;



-- Architecture implementation (INSERT YOUR IMPLEMENTATION HERE)
architecture behavioral of UART_RX is
    --cítace a registre
    signal clk_ctr  : std_logic_vector(3 downto 0);
    signal data_ctr : std_logic_vector(2 downto 0);
    signal sreg     : std_logic_vector(7 downto 0);

    signal rx_read      : std_logic;
    signal rst_clk_ctr  : std_logic;
    signal rst_data_ctr : std_logic;

    signal cmp_7    : std_logic;
    signal cmp_15   : std_logic;
    signal cmp_8    : std_logic;

begin
    --komparátory
    cmp_7 <= '1' when clk_ctr = "0111" else '0';
    cmp_15 <= '1' when clk_ctr = "1111" else '0';
    cmp_8 <= '1' when data_ctr = "111" else '0';

    --CLOCK_COUNTER
    process (CLK)
    begin
        if rising_edge(CLK) then
            if RST = '1' or rst_clk_ctr = '1' then
                clk_ctr <= (others => '0');
            else
                clk_ctr <= clk_ctr + 1;
            end if;
        end if;
    end process;

    --DATA_COUNTER
    process (CLK)
    begin
        if rising_edge(CLK) then
            if RST = '1' or rst_data_ctr = '1' then
                data_ctr <= (others => '0');
            elsif rx_read = '1' then
                data_ctr <= data_ctr + 1;
            end if;
        end if;
    end process;

    --shift register
    process (CLK)
    begin
        if rising_edge(CLK) then
            if rx_read = '1' then
                sreg <= DIN & sreg(7 downto 1);
            end if;
        end if;
    end process;

    --výstup
    DOUT <= sreg;

    --FSM



    -- Instance of RX FSM
    fsm: entity work.UART_RX_FSM
    port map (
        CLK => CLK,
        RST => RST,
        DIN => DIN,

        CMP_7 => cmp_7,
        CMP_15 => cmp_15,
        CMP_8 => cmp_8,

        READ_EN => rx_read,
        RST_CLK_CTR => rst_clk_ctr,
        RST_DATA_CTR => rst_data_ctr,
        DOUT_VLD => DOUT_VLD
    );

end architecture;
