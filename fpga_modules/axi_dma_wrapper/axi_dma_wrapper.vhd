----------------------------------------------------------------------------------
--! @file        axi_dma_wrapper.vhd
--! @brief       AXI DMA Wrapper Top Module
--! @details
--!              This module instantiates and connects the AXI DMA IP core, interfacing
--!              with AXI-Lite control, AXI memory-mapped MM2S and S2MM, and AXI-Stream interfaces.
--!              It provides clock domain isolation and direct port mapping to the DMA core.
--!
--! @author      Rodrigo Gordillo Durán
----------------------------------------------------------------------------------

library IEEE;
use IEEE.STD_LOGIC_1164.all;

----------------------------------------------------------------------------------
--! @brief     Entity declaration for AXI DMA wrapper
--! @details   Contains port definitions for control, streaming, and memory-mapped AXI buses
----------------------------------------------------------------------------------
entity axi_dma_wrapper is
  port (
    s_axi_lite_aclk        : in  std_logic;
    m_axi_mm2s_aclk        : in  std_logic;
    m_axi_s2mm_aclk        : in  std_logic;
    axi_resetn             : in  std_logic;
    s_axi_lite_awvalid     : in  std_logic;
    s_axi_lite_awready     : out std_logic;
    s_axi_lite_awaddr      : in  std_logic_vector(9 downto 0);
    s_axi_lite_wvalid      : in  std_logic;
    s_axi_lite_wready      : out std_logic;
    s_axi_lite_wdata       : in  std_logic_vector(31 downto 0);
    s_axi_lite_bresp       : out std_logic_vector(1 downto 0);
    s_axi_lite_bvalid      : out std_logic;
    s_axi_lite_bready      : in  std_logic;
    s_axi_lite_arvalid     : in  std_logic;
    s_axi_lite_arready     : out std_logic;
    s_axi_lite_araddr      : in  std_logic_vector(9 downto 0);
    s_axi_lite_rvalid      : out std_logic;
    s_axi_lite_rready      : in  std_logic;
    s_axi_lite_rdata       : out std_logic_vector(31 downto 0);
    s_axi_lite_rresp       : out std_logic_vector(1 downto 0);
    m_axi_mm2s_araddr      : out std_logic_vector(31 downto 0);
    m_axi_mm2s_arlen       : out std_logic_vector(7 downto 0);
    m_axi_mm2s_arsize      : out std_logic_vector(2 downto 0);
    m_axi_mm2s_arburst     : out std_logic_vector(1 downto 0);
    m_axi_mm2s_arprot      : out std_logic_vector(2 downto 0);
    m_axi_mm2s_arcache     : out std_logic_vector(3 downto 0);
    m_axi_mm2s_arvalid     : out std_logic;
    m_axi_mm2s_arready     : in  std_logic;
    m_axi_mm2s_rdata       : in  std_logic_vector(127 downto 0);
    m_axi_mm2s_rresp       : in  std_logic_vector(1 downto 0);
    m_axi_mm2s_rlast       : in  std_logic;
    m_axi_mm2s_rvalid      : in  std_logic;
    m_axi_mm2s_rready      : out std_logic;
    mm2s_prmry_reset_out_n : out std_logic;
    m_axis_mm2s_tdata      : out std_logic_vector(63 downto 0);
    m_axis_mm2s_tkeep      : out std_logic_vector(7 downto 0);
    m_axis_mm2s_tvalid     : out std_logic;
    m_axis_mm2s_tready     : in  std_logic;
    m_axis_mm2s_tlast      : out std_logic;
    m_axi_s2mm_awaddr      : out std_logic_vector(31 downto 0);
    m_axi_s2mm_awlen       : out std_logic_vector(7 downto 0);
    m_axi_s2mm_awsize      : out std_logic_vector(2 downto 0);
    m_axi_s2mm_awburst     : out std_logic_vector(1 downto 0);
    m_axi_s2mm_awprot      : out std_logic_vector(2 downto 0);
    m_axi_s2mm_awcache     : out std_logic_vector(3 downto 0);
    m_axi_s2mm_awvalid     : out std_logic;
    m_axi_s2mm_awready     : in  std_logic;
    m_axi_s2mm_wdata       : out std_logic_vector(127 downto 0);
    m_axi_s2mm_wstrb       : out std_logic_vector(15 downto 0);
    m_axi_s2mm_wlast       : out std_logic;
    m_axi_s2mm_wvalid      : out std_logic;
    m_axi_s2mm_wready      : in  std_logic;
    m_axi_s2mm_bresp       : in  std_logic_vector(1 downto 0);
    m_axi_s2mm_bvalid      : in  std_logic;
    m_axi_s2mm_bready      : out std_logic;
    s2mm_prmry_reset_out_n : out std_logic;
    s_axis_s2mm_tdata      : in  std_logic_vector(63 downto 0);
    s_axis_s2mm_tkeep      : in  std_logic_vector(7 downto 0);
    s_axis_s2mm_tvalid     : in  std_logic;
    s_axis_s2mm_tready     : out std_logic;
    s_axis_s2mm_tlast      : in  std_logic;
    mm2s_introut           : out std_logic;
    s2mm_introut           : out std_logic;
    axi_dma_tstvec         : out std_logic_vector(31 downto 0)
    );
end axi_dma_wrapper;

----------------------------------------------------------------------------------
--! @brief     Instantiates the DMA IP core and connects ports 1:1 to the wrapper entity
----------------------------------------------------------------------------------
architecture Behavioral of axi_dma_wrapper is
  component axi_dma_0 is
    port (
      s_axi_lite_aclk        : in  std_logic;
      m_axi_mm2s_aclk        : in  std_logic;
      m_axi_s2mm_aclk        : in  std_logic;
      axi_resetn             : in  std_logic;
      s_axi_lite_awvalid     : in  std_logic;
      s_axi_lite_awready     : out std_logic;
      s_axi_lite_awaddr      : in  std_logic_vector(9 downto 0);
      s_axi_lite_wvalid      : in  std_logic;
      s_axi_lite_wready      : out std_logic;
      s_axi_lite_wdata       : in  std_logic_vector(31 downto 0);
      s_axi_lite_bresp       : out std_logic_vector(1 downto 0);
      s_axi_lite_bvalid      : out std_logic;
      s_axi_lite_bready      : in  std_logic;
      s_axi_lite_arvalid     : in  std_logic;
      s_axi_lite_arready     : out std_logic;
      s_axi_lite_araddr      : in  std_logic_vector(9 downto 0);
      s_axi_lite_rvalid      : out std_logic;
      s_axi_lite_rready      : in  std_logic;
      s_axi_lite_rdata       : out std_logic_vector(31 downto 0);
      s_axi_lite_rresp       : out std_logic_vector(1 downto 0);
      m_axi_mm2s_araddr      : out std_logic_vector(31 downto 0);
      m_axi_mm2s_arlen       : out std_logic_vector(7 downto 0);
      m_axi_mm2s_arsize      : out std_logic_vector(2 downto 0);
      m_axi_mm2s_arburst     : out std_logic_vector(1 downto 0);
      m_axi_mm2s_arprot      : out std_logic_vector(2 downto 0);
      m_axi_mm2s_arcache     : out std_logic_vector(3 downto 0);
      m_axi_mm2s_arvalid     : out std_logic;
      m_axi_mm2s_arready     : in  std_logic;
      m_axi_mm2s_rdata       : in  std_logic_vector(127 downto 0);
      m_axi_mm2s_rresp       : in  std_logic_vector(1 downto 0);
      m_axi_mm2s_rlast       : in  std_logic;
      m_axi_mm2s_rvalid      : in  std_logic;
      m_axi_mm2s_rready      : out std_logic;
      mm2s_prmry_reset_out_n : out std_logic;
      m_axis_mm2s_tdata      : out std_logic_vector(63 downto 0);
      m_axis_mm2s_tkeep      : out std_logic_vector(7 downto 0);
      m_axis_mm2s_tvalid     : out std_logic;
      m_axis_mm2s_tready     : in  std_logic;
      m_axis_mm2s_tlast      : out std_logic;
      m_axi_s2mm_awaddr      : out std_logic_vector(31 downto 0);
      m_axi_s2mm_awlen       : out std_logic_vector(7 downto 0);
      m_axi_s2mm_awsize      : out std_logic_vector(2 downto 0);
      m_axi_s2mm_awburst     : out std_logic_vector(1 downto 0);
      m_axi_s2mm_awprot      : out std_logic_vector(2 downto 0);
      m_axi_s2mm_awcache     : out std_logic_vector(3 downto 0);
      m_axi_s2mm_awvalid     : out std_logic;
      m_axi_s2mm_awready     : in  std_logic;
      m_axi_s2mm_wdata       : out std_logic_vector(127 downto 0);
      m_axi_s2mm_wstrb       : out std_logic_vector(15 downto 0);
      m_axi_s2mm_wlast       : out std_logic;
      m_axi_s2mm_wvalid      : out std_logic;
      m_axi_s2mm_wready      : in  std_logic;
      m_axi_s2mm_bresp       : in  std_logic_vector(1 downto 0);
      m_axi_s2mm_bvalid      : in  std_logic;
      m_axi_s2mm_bready      : out std_logic;
      s2mm_prmry_reset_out_n : out std_logic;
      s_axis_s2mm_tdata      : in  std_logic_vector(63 downto 0);
      s_axis_s2mm_tkeep      : in  std_logic_vector(7 downto 0);
      s_axis_s2mm_tvalid     : in  std_logic;
      s_axis_s2mm_tready     : out std_logic;
      s_axis_s2mm_tlast      : in  std_logic;
      mm2s_introut           : out std_logic;
      s2mm_introut           : out std_logic;
      axi_dma_tstvec         : out std_logic_vector(31 downto 0)
      );
  end component axi_dma_0;

begin

  axi_dma : axi_dma_0
    port map (
      s_axi_lite_aclk        => s_axi_lite_aclk,
      m_axi_mm2s_aclk        => m_axi_mm2s_aclk,
      m_axi_s2mm_aclk        => m_axi_s2mm_aclk,
      axi_resetn             => axi_resetn,
      s_axi_lite_awvalid     => s_axi_lite_awvalid,
      s_axi_lite_awready     => s_axi_lite_awready,
      s_axi_lite_awaddr      => s_axi_lite_awaddr,
      s_axi_lite_wvalid      => s_axi_lite_wvalid,
      s_axi_lite_wready      => s_axi_lite_wready,
      s_axi_lite_wdata       => s_axi_lite_wdata,
      s_axi_lite_bresp       => s_axi_lite_bresp,
      s_axi_lite_bvalid      => s_axi_lite_bvalid,
      s_axi_lite_bready      => s_axi_lite_bready,
      s_axi_lite_arvalid     => s_axi_lite_arvalid,
      s_axi_lite_arready     => s_axi_lite_arready,
      s_axi_lite_araddr      => s_axi_lite_araddr,
      s_axi_lite_rvalid      => s_axi_lite_rvalid,
      s_axi_lite_rready      => s_axi_lite_rready,
      s_axi_lite_rdata       => s_axi_lite_rdata,
      s_axi_lite_rresp       => s_axi_lite_rresp,
      m_axi_mm2s_araddr      => m_axi_mm2s_araddr,
      m_axi_mm2s_arlen       => m_axi_mm2s_arlen,
      m_axi_mm2s_arsize      => m_axi_mm2s_arsize,
      m_axi_mm2s_arburst     => m_axi_mm2s_arburst,
      m_axi_mm2s_arprot      => m_axi_mm2s_arprot,
      m_axi_mm2s_arcache     => m_axi_mm2s_arcache,
      m_axi_mm2s_arvalid     => m_axi_mm2s_arvalid,
      m_axi_mm2s_arready     => m_axi_mm2s_arready,
      m_axi_mm2s_rdata       => m_axi_mm2s_rdata,
      m_axi_mm2s_rresp       => m_axi_mm2s_rresp,
      m_axi_mm2s_rlast       => m_axi_mm2s_rlast,
      m_axi_mm2s_rvalid      => m_axi_mm2s_rvalid,
      m_axi_mm2s_rready      => m_axi_mm2s_rready,
      mm2s_prmry_reset_out_n => mm2s_prmry_reset_out_n,
      m_axis_mm2s_tdata      => m_axis_mm2s_tdata,
      m_axis_mm2s_tkeep      => m_axis_mm2s_tkeep,
      m_axis_mm2s_tvalid     => m_axis_mm2s_tvalid,
      m_axis_mm2s_tready     => m_axis_mm2s_tready,
      m_axis_mm2s_tlast      => m_axis_mm2s_tlast,
      m_axi_s2mm_awaddr      => m_axi_s2mm_awaddr,
      m_axi_s2mm_awlen       => m_axi_s2mm_awlen,
      m_axi_s2mm_awsize      => m_axi_s2mm_awsize,
      m_axi_s2mm_awburst     => m_axi_s2mm_awburst,
      m_axi_s2mm_awprot      => m_axi_s2mm_awprot,
      m_axi_s2mm_awcache     => m_axi_s2mm_awcache,
      m_axi_s2mm_awvalid     => m_axi_s2mm_awvalid,
      m_axi_s2mm_awready     => m_axi_s2mm_awready,
      m_axi_s2mm_wdata       => m_axi_s2mm_wdata,
      m_axi_s2mm_wstrb       => m_axi_s2mm_wstrb,
      m_axi_s2mm_wlast       => m_axi_s2mm_wlast,
      m_axi_s2mm_wvalid      => m_axi_s2mm_wvalid,
      m_axi_s2mm_wready      => m_axi_s2mm_wready,
      m_axi_s2mm_bresp       => m_axi_s2mm_bresp,
      m_axi_s2mm_bvalid      => m_axi_s2mm_bvalid,
      m_axi_s2mm_bready      => m_axi_s2mm_bready,
      s2mm_prmry_reset_out_n => s2mm_prmry_reset_out_n,
      s_axis_s2mm_tdata      => s_axis_s2mm_tdata,
      s_axis_s2mm_tkeep      => s_axis_s2mm_tkeep,
      s_axis_s2mm_tvalid     => s_axis_s2mm_tvalid,
      s_axis_s2mm_tready     => s_axis_s2mm_tready,
      s_axis_s2mm_tlast      => s_axis_s2mm_tlast,
      mm2s_introut           => mm2s_introut,
      s2mm_introut           => s2mm_introut,
      axi_dma_tstvec         => axi_dma_tstvec
      );

end Behavioral;
