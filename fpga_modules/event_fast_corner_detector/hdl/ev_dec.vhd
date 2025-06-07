----------------------------------------------------------------------------------
--! @file        ev_dec.vhd
--! @brief       Event Decoder for Event-Based Camera
--! @details     
--!              This module decodes a single 64-bit event word into its constituent fields:
--!              spatial coordinates (X, Y), event polarity, and timestamp.
--!              It is used as a preprocessing step before feeding events into the
--!              FAST corner detection pipeline or other event-driven logic.
--!
--!              **Event format (64 bits):**
--!                - [63:58]   Reserved (unused)
--!                - [57:49]   X coordinate (9 bits)
--!                - [48:43]   Reserved (unused)
--!                - [42:34]   Y coordinate (9 bits)
--!                - [33:32]   Polarity (2 bits)
--!                - [31:0]    Timestamp (32 bits)
--!
--!              The decoding is implemented as simple concurrent assignments.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.all;

----------------------------------------------------------------------------------
--! @brief       Decodes a 64-bit event into spatial and temporal components
--! @details
--!              **Inputs:**
--!               - data_in: 64-bit input word representing a full event packet.
--!
--!              **Outputs:**
--!               - x: Extracted 9-bit X coordinate from bits [57:49].
--!               - y: Extracted 9-bit Y coordinate from bits [42:34].
--!               - pol: 2-bit polarity from bits [33:32].
--!               - timestamp: 32-bit timestamp from bits [31:0].
----------------------------------------------------------------------------------
entity ev_dec is
  port (data_in   : in  std_logic_vector (63 downto 0);
        x         : out std_logic_vector (8 downto 0);
        y         : out std_logic_vector (8 downto 0);
        pol       : out std_logic_vector (1 downto 0);
        timestamp : out std_logic_vector (31 downto 0));
end ev_dec;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              Performs direct extraction of bit fields from the 64-bit `data_in` signal.
--!              All outputs are assigned concurrently without any sequential or clocked logic.
----------------------------------------------------------------------------------
architecture Behavioral of ev_dec is

begin
  --------------------------------------------------------------------------------
  -- @outputs: Output signals assignment
  --------------------------------------------------------------------------------
  x         <= data_in(57 downto 49);   -- 9-bit X coordinate
  y         <= data_in(42 downto 34);   -- 9-bit Y coordinate
  pol       <= data_in(33 downto 32);   -- 2-bit polarity
  timestamp <= data_in(31 downto 0);    -- 32-bit timestamp

end Behavioral;





