----------------------------------------------------------------------------------
--! @file        pkg_types.vhd
--! @brief       Type Definitions for FAST Corner Detector Modules
--! @details
--!              This package provides reusable type declarations for data structures
--!              used throughout the event-based corner detection pipeline.
--!              It includes record types and array types for timestamp-index pairs,
--!              generic integer arrays, and fixed-size unsigned arrays.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------


library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

----------------------------------------------------------------------------------
--! @brief       Shared type declarations for internal modules
----------------------------------------------------------------------------------
package pkg_types is

  ----------------------------------------------------------------------------------
  --! @brief A record to store a timestamp and its corresponding index.
  --! @details Used for pairing time-stamps with circular buffer indices.
  ----------------------------------------------------------------------------------
  type ts_idx_pair is record
    ts  : unsigned(31 downto 0);
    idx : integer;
  end record;

  ----------------------------------------------------------------------------------
  --! @brief   An array of timestamp-index pairs.
  --! @details Supports dynamic indexing using natural range in declarations.
  ----------------------------------------------------------------------------------
  type ts_idx_pair_vector is array (natural range <>) of ts_idx_pair;

  ----------------------------------------------------------------------------------
  --! @brief   Generic array of integers.
  --! @details Used for index tracking and streak evaluations.
  ----------------------------------------------------------------------------------
  type int_array is array (natural range <>) of integer;

  ----------------------------------------------------------------------------------
  --! @brief   Fixed-size array of 4 unsigned 32-bit elements.
  --! @details Useful for storing register values or timestamp sets.
  ----------------------------------------------------------------------------------
  type unsigned32_4el_array is array (3 downto 0) of unsigned(31 downto 0);

end package pkg_types;
