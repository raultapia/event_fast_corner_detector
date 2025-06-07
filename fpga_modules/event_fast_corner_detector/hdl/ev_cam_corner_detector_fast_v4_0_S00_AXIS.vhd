----------------------------------------------------------------------------------
--! @file        ev_cam_corner_detector_fast_v4_0_S00_AXIS.vhd
--! @brief       AXI4-Stream Slave Stub Interface
--! @details     
--!              This module implements a minimal AXI4-Stream slave interface,
--!              designed to act as a placeholder for future input data handling
--!              in the FAST corner detection pipeline.
--!
--!              Key Features:
--!              - Fully AXI4-Stream compliant interface
--!              - Always asserts `TREADY` (i.e., always ready to accept data)
--!              - No processing logic (stub only)
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------

library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

----------------------------------------------------------------------------------
--! @brief AXI4-Stream Slave Interface Stub
--! @details
--!              **Generics:**
--!               - C_S_AXIS_TDATA_WIDTH: Bit-width of input data (default: 32)
--!
--!              **Inputs:**
--!               - S_AXIS_ACLK: Clock signal for the AXI-Stream domain
--!               - S_AXIS_ARESETN: Active-low reset signal
--!               - S_AXIS_TDATA: Streamed input data
--!               - S_AXIS_TSTRB: Byte strobe for input data
--!               - S_AXIS_TLAST: End-of-packet indicator
--!               - S_AXIS_TVALID: Indicates when input data is valid
--!
--!              **Outputs:**
--!               - S_AXIS_TREADY: Constantly asserted to signal readiness to receive data
----------------------------------------------------------------------------------
entity ev_cam_corner_detector_fast_v4_0_S00_AXIS is
  generic (
    C_S_AXIS_TDATA_WIDTH : integer := 32
    );
  port (

    S_AXIS_ACLK    : in  std_logic;
    S_AXIS_ARESETN : in  std_logic;
    S_AXIS_TREADY  : out std_logic;
    S_AXIS_TDATA   : in  std_logic_vector(C_S_AXIS_TDATA_WIDTH-1 downto 0);
    S_AXIS_TSTRB   : in  std_logic_vector((C_S_AXIS_TDATA_WIDTH/8)-1 downto 0);
    S_AXIS_TLAST   : in  std_logic;
    S_AXIS_TVALID  : in  std_logic
    );
end ev_cam_corner_detector_fast_v4_0_S00_AXIS;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              A minimal architecture where `TREADY` is hardwired to `'1'`, allowing
--!              continuous data flow from any AXI4-Stream master. This design enables
--!              quick integration testing and can be expanded with processing logic later.
----------------------------------------------------------------------------------
architecture arch_imp of ev_cam_corner_detector_fast_v4_0_S00_AXIS is
  --------------------------------------------------------------------------------
  -- @signals: Signals definition
  --------------------------------------------------------------------------------
  signal axis_tready : std_logic;

begin
  --------------------------------------------------------------------------------
  -- @outputs: Output signals assignment
  --------------------------------------------------------------------------------

  S_AXIS_TREADY <= axis_tready;

  axis_tready <= '1';

end arch_imp;
