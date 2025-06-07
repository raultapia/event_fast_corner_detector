----------------------------------------------------------------------------------
--! @file        update_corner_data.vhd
--! @brief       Output corner data formatter for FAST detector
--! @details     
--!              This module receives event information (coordinates, polarity, and timestamp)
--!              and formats it into a 64-bit word according to a specific layout used
--!              for storage or downstream processing.
--!
--!              A fixed delay of 10 clock cycles is introduced
--!              to align the output with the `found_corner` signal, which is asserted
--!              after corner detection is complete.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.all;

----------------------------------------------------------------------------------
--! @brief Formats corner metadata into a 64-bit structure with timing alignment
--! @details
--!              **Inputs:**
--!               - clk: Clock input signal.
--!               - rst: Synchronous active-low reset input.
--!               - new_event: High when a new event is to be captured and formatted.
--!               - x, y: Coordinates of the event.
--!               - pol: Polarity of the event.
--!               - timestamp: Timestamp of the event.
--!
--!              **Outputs:**
--!               - corner_data: 6Word combining position, polarity, and timestamp,
--!                           aligned in time with the corner detection result.
----------------------------------------------------------------------------------
entity update_corner_data is

  port (
    clk : in std_logic;
    rst : in std_logic;

    new_event : in std_logic;
    x         : in std_logic_vector(8 downto 0);
    y         : in std_logic_vector(8 downto 0);
    pol       : in std_logic_vector(1 downto 0);
    timestamp : in std_logic_vector(31 downto 0);

    corner_data : out std_logic_vector(63 downto 0)
    );
end update_corner_data;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              Implements a lightweight delay mechanism to ensure temporal alignment between
--!              the incoming event data and the corresponding corner detection result.
--!
--!              Key features include:
--!
--!              1. **Formatting Logic:**
--!                  - Concatenates zero padding, X and Y coordinates, polarity, and timestamp
--!                      into a single 64-bit word according to a predefined layout.
--!
--!              2. **Delay Pipeline:**
--!                  - Uses a simple counter to introduce a 10-cycle delay between receiving a new
--!                      event and updating the `corner_data` output.
--!                  - Ensures the data is valid and synchronized when the downstream logic
--!                      asserts the `found_corner` signal.
--!
--!              The architecture maintains two internal registers: one for the formatted event data
--!              (`c_corner_data_prev`) and another for its delayed output (`c_corner_data`).
----------------------------------------------------------------------------------
architecture Behavioral of update_corner_data is

  --------------------------------------------------------------------------------
  --! @signals: Signals definition
  --------------------------------------------------------------------------------

  signal c_corner_data, n_corner_data           : std_logic_vector (63 downto 0);
  signal c_corner_data_prev, n_corner_data_prev : std_logic_vector (63 downto 0);
  signal c_count, n_count                       : integer                      := 0;
  constant zeros_6                              : std_logic_vector(5 downto 0) := (others => '0');

begin

  --------------------------------------------------------------------------------
  --! @outputs: Output signals assignment
  --------------------------------------------------------------------------------
  corner_data <= c_corner_data;

  --------------------------------------------------------------------------------
  -- @process sinc: Registers update
  --! @brief  Registers update.
  --------------------------------------------------------------------------------
  sinc : process(clk)
  begin
    if (rising_edge (clk)) then
      if(rst = '0') then
        c_corner_data      <= (others => '0');
        c_count            <= 0;
        c_corner_data_prev <= (others => '0');
      else
        c_corner_data      <= n_corner_data;
        c_count            <= n_count;
        c_corner_data_prev <= n_corner_data_prev;
      end if;
    end if;
  end process;

  --------------------------------------------------------------------------------
  -- @process comb: Combinational logic
  --! @brief  Combinational logic.
  --------------------------------------------------------------------------------
  comb : process(x, y, pol, timestamp, new_event, c_corner_data, c_count, c_corner_data_prev)

  begin
    n_corner_data      <= c_corner_data;
    n_corner_data_prev <= c_corner_data_prev;

    n_count <= c_count + 1;

    if (new_event = '1') then
      n_corner_data_prev <= zeros_6 & x & zeros_6 & y & pol & timestamp;
      n_count            <= 0;
    end if;


    if (c_count = 9) then
      n_corner_data <= c_corner_data_prev;
      n_count       <= 0;
    end if;

  end process;

end Behavioral;







