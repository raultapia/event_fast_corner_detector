----------------------------------------------------------------------------------
--! @file        out_stream_mngr.vhd
--! @brief       Module for controlling a trigger signal based on write events.
--! @details     Generates a trigger after a fixed number of writes, helping coordinate
--!              data output mechanisms in a system.
--! 
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.all;

use IEEE.NUMERIC_STD.all;

----------------------------------------------------------------------------------
--! @brief       Emits a trigger after a predefined number of write events.
--! @details
--!              **Generics:**
--!               - limit: Number of corners to be stored in a batch.
--!
--!              **Inputs:**
--!               - clk: Clock input signal.
--!               - rst: Synchronous active-low reset input.
--!               - we: Write enable input; each pulse increments a counter.
--!
--!              **Outputs:**
--!               - trigger: Output pulse indicating the limit has been reached.
--!               - addr: 8-bit output address that counts write events up to the limit.
----------------------------------------------------------------------------------

entity out_stream_mngr is
  generic (limit : integer := 256);
  port(
    clk     : in  std_logic;
    rst     : in  std_logic;
    we      : in  std_logic;
    trigger : out std_logic;
    addr    : out std_logic_vector(7 downto 0)
    );
end out_stream_mngr;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              The architecture determines the next address and whether to emit a
--!              trigger. When `we` is asserted:
--!                  - The internal address is incremented.
--!                  - If the address reaches `limit - 1`, the trigger is set high for one cycle and the 
--!                      address is reset to zero.
--!
--!              This module enables simple event-count-based triggering logic, useful for coordinating buffered
--!              data transfers, streaming control, or batch processing scenarios.
----------------------------------------------------------------------------------

architecture Behavioral of out_stream_mngr is

  --------------------------------------------------------------------------------
  -- @signals: Signals definition
  --------------------------------------------------------------------------------

  signal c_addr, n_addr       : std_logic_vector (7 downto 0);
  signal c_trigger, n_trigger : std_logic;

begin

--------------------------------------------------------------------------------
-- @outputs: Output signals assignment
--------------------------------------------------------------------------------

  trigger <= c_trigger;
  addr    <= c_addr;

  --------------------------------------------------------------------------------
  -- @process sinc: Registers update
  --! @brief  Registers update.
  --------------------------------------------------------------------------------
  sinc : process(clk)
  begin
    if (rising_edge (clk)) then
      if(rst = '0') then
        c_addr    <= (others => '0');
        c_trigger <= '0';
      else
        c_addr    <= n_addr;
        c_trigger <= n_trigger;
      end if;
    end if;
  end process;

  --------------------------------------------------------------------------------
  -- @process comb: Combinational logic
  --! @brief  Combinational logic.
  --------------------------------------------------------------------------------
  comb : process(we, c_addr, c_trigger)

  begin
    n_addr    <= c_addr;
    n_trigger <= c_trigger;
    n_trigger <= '0';

    if(we = '1') then

      n_addr <= std_logic_vector(unsigned(c_addr) + 1);
      if(to_integer(unsigned(c_addr)) = limit - 1) then
        n_trigger <= '1';
        n_addr    <= (others => '0');
      end if;
    end if;

  end process;

end Behavioral;
