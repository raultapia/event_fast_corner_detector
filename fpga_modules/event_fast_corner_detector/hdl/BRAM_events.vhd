----------------------------------------------------------------------------------
--! @file        BRAM_events.vhd
--! @brief       Dual dual-port BRAM wrapper for event history buffer
--! @details     
--!              This module wraps two independent instances of dual-port block RAM:
--!                - `blk_mem_gen_0`: manages one half of the event map
--!                - `blk_mem_gen_1`: manages the other half
--!
--!              Each BRAM supports:
--!                - Two fully independent ports (A and B)
--!                - 32-bit data width
--!                - 16-bit address range, 43200 entries per BRAM
--!
--!              This configuration allows concurrent reads and writes to both BRAMs,
--!              making it suitable for high-throughput timestamped event buffering
--!              in the FAST feature detection pipeline.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------

library IEEE;
use IEEE.STD_LOGIC_1164.all;

----------------------------------------------------------------------------------
--! @brief       Wrapper for two dual-port BRAM blocks
--! @details
--!              **Memory Characteristics:**
--!               - Two BRAM instances (`blk_mem_gen_0` and `blk_mem_gen_1`)
--!               - Word width: 32 bits
--!               - Address width: 16 bits, 43200 locations per instance
--!
--!              **Inputs (each BRAM):**
--!               - clka_*, clkb_*: Independent clock signals for each port.
--!               - wea_*, web_*: Write enable signals (active-high) for each port.
--!               - addra_*, addrb_*: 16-bit addresses specifying read/write locations for each port.
--!               - dina_*, dinb_*: 32-bit data inputs for write operations for each port.
--!
--!              **Outputs (each BRAM):**
--!               - douta_*, doutb_*: 32-bit data output for read operations for each port.
----------------------------------------------------------------------------------
entity BRAM_events is
  port (
    -- BRAM 0 Port A
    clka_1  : in  std_logic;
    wea_1   : in  std_logic_vector(0 downto 0);
    addra_1 : in  std_logic_vector(15 downto 0);
    dina_1  : in  std_logic_vector(31 downto 0);
    douta_1 : out std_logic_vector(31 downto 0);

    -- BRAM 0 Port B
    clkb_1  : in  std_logic;
    web_1   : in  std_logic_vector(0 downto 0);
    addrb_1 : in  std_logic_vector(15 downto 0);
    dinb_1  : in  std_logic_vector(31 downto 0);
    doutb_1 : out std_logic_vector(31 downto 0);

    -- BRAM 1 Port A
    clka_2  : in  std_logic;
    wea_2   : in  std_logic_vector(0 downto 0);
    addra_2 : in  std_logic_vector(15 downto 0);
    dina_2  : in  std_logic_vector(31 downto 0);
    douta_2 : out std_logic_vector(31 downto 0);

    -- BRAM 1 Port B
    clkb_2  : in  std_logic;
    web_2   : in  std_logic_vector(0 downto 0);
    addrb_2 : in  std_logic_vector(15 downto 0);
    dinb_2  : in  std_logic_vector(31 downto 0);
    doutb_2 : out std_logic_vector(31 downto 0)

    );
end BRAM_events;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              This architecture does not contain behavioral logic. It simply maps the
--!              entity's I/O ports to the underlying IP core and exposes it as a modular
--!              component for memory storage and retrieval of event data.
----------------------------------------------------------------------------------
architecture Behavioral of BRAM_events is

  component blk_mem_gen_0
    port (
      clka  : in  std_logic;
      wea   : in  std_logic_vector(0 downto 0);
      addra : in  std_logic_vector(15 downto 0);
      dina  : in  std_logic_vector(31 downto 0);
      douta : out std_logic_vector(31 downto 0);
      clkb  : in  std_logic;
      web   : in  std_logic_vector(0 downto 0);
      addrb : in  std_logic_vector(15 downto 0);
      dinb  : in  std_logic_vector(31 downto 0);
      doutb : out std_logic_vector(31 downto 0)
      );
  end component;

  component blk_mem_gen_1
    port (
      clka  : in  std_logic;
      wea   : in  std_logic_vector(0 downto 0);
      addra : in  std_logic_vector(15 downto 0);
      dina  : in  std_logic_vector(31 downto 0);
      douta : out std_logic_vector(31 downto 0);
      clkb  : in  std_logic;
      web   : in  std_logic_vector(0 downto 0);
      addrb : in  std_logic_vector(15 downto 0);
      dinb  : in  std_logic_vector(31 downto 0);
      doutb : out std_logic_vector(31 downto 0)
      );
  end component;

begin

  tab_1 : blk_mem_gen_0
    port map(
      clka  => clka_1,
      wea   => wea_1,
      addra => addra_1,
      dina  => dina_1,
      douta => douta_1,
      clkb  => clkb_1,
      web   => web_1,
      addrb => addrb_1,
      dinb  => dinb_1,
      doutb => doutb_1
      );

  tab_2 : blk_mem_gen_1
    port map(
      clka  => clka_2,
      wea   => wea_2,
      addra => addra_2,
      dina  => dina_2,
      douta => douta_2,
      clkb  => clkb_2,
      web   => web_2,
      addrb => addrb_2,
      dinb  => dinb_2,
      doutb => doutb_2
      );

end Behavioral;
