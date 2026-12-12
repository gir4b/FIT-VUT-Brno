-- uart_rx_fsm.vhd: UART controller - finite state machine controlling RX side
-- Author: gir4b


library ieee;
use ieee.std_logic_1164.all;
use ieee.std_logic_unsigned.all;



entity UART_RX_FSM is
    port(
       CLK          : in std_logic;
       RST          : in std_logic;
       DIN          : in std_logic;

       CMP_7        : in std_logic;
       CMP_15       : in std_logic;
       CMP_8        : in std_logic;

       READ_EN      : out std_logic;
       RST_CLK_CTR  : out std_logic;
       RST_DATA_CTR : out std_logic;
       DOUT_VLD     : out std_logic

    );
end entity;



architecture behavioral of UART_RX_FSM is
    type state_type is (IDLE, START, DATA, STOP);

    signal state    : state_type;
    signal next_state: state_type;
begin
    state_reg: process (CLK)
    begin
        if rising_edge(CLK) then
            if RST = '1' then
                state <= IDLE;
            else
                state <= next_state;
            end if;
        end if;
    end process;

    next_state_logic: process (state, DIN, CMP_7, CMP_15, CMP_8)
    begin
        READ_EN <= '0';
        RST_CLK_CTR <= '0';
        RST_DATA_CTR <= '0';
        DOUT_VLD <= '0';
        next_state <= state;

        case state is
            when IDLE =>
                RST_CLK_CTR <= '1';
                RST_DATA_CTR <= '1';

                if DIN = '0' then
                    next_state <= START;
                end if;
            
            when START =>
                if CMP_7 = '1' then
                    RST_CLK_CTR <= '1';
                    if DIN = '0' then
                        next_state <= DATA;
                    else
                        next_state <= IDLE;
                    end if;
                end if;
            
            when DATA =>
                if CMP_15 = '1' then
                    RST_CLK_CTR <= '1';
                    READ_EN <= '1';
                    if CMP_8 = '1' then
                        next_state <= STOP;
                    end if;
                end if;
            when STOP =>
                if CMP_15 = '1' then
                    DOUT_VLD <= '1';
                    next_state <= IDLE;
                end if;
            when others =>
                next_state <= IDLE;
        end case;
    end process;


end architecture;
