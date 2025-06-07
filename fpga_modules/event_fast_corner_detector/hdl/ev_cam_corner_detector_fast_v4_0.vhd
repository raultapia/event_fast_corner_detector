----------------------------------------------------------------------------------
--! @file        ev_cam_corner_detector_fast_v4_0.vhd
--! @brief       Top-level architecture for FAST Corner Detector (Event-Based)
--! @details     
--!              This top-level module connects all subcomponents of an FPGA-based
--!              implementation of the FAST algorithm for corner detection using
--!              asynchronous (event-based) image sensors.
--!
--!              Submodules include:
--!              - AXI-Lite interface for configuration
--!              - AXI-Stream input and output interfaces
--!              - Event decoder
--!              - Dual-port BRAMs for event history and corner data
--!              - FAST detection core logic
--!              - Output stream manager to handle timing
--!
--!              The system is designed for high-speed, low-latency corner detection
--!              in neuromorphic vision systems.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------

library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

----------------------------------------------------------------------------------
--! @brief Entry point module with AXI interfaces and internal component wiring
--! @details
--!              **Generics:**
--!                  - corner_stream_size: Max number of corners per stream cycle
--!                  - min/max inner/outer streak lengths: FAST tuning parameters
--!                  - AXI interface widths
--!
--!              **AXI Interfaces:**
--!                  - S00_AXI: AXI-Lite slave for configuration (4 registers)
--!                  - S00_AXIS: AXI-Stream slave for input event data
--!                  - M00_AXIS: AXI-Stream master for corner output data
----------------------------------------------------------------------------------
entity ev_cam_corner_detector_fast_v4_0 is
  generic (
    corner_stream_size      : integer := 256;
    min_inner_streak_length : integer := 3;
    max_inner_streak_length : integer := 6;
    min_outer_streak_length : integer := 4;
    max_outer_streak_length : integer := 8;

    -- Parameters of Axi Slave Bus Interface S00_AXI
    C_S00_AXI_DATA_WIDTH : integer := 32;
    C_S00_AXI_ADDR_WIDTH : integer := 4;

    -- Parameters of Axi Slave Bus Interface S00_AXIS
    C_S00_AXIS_TDATA_WIDTH : integer := 64;

    -- Parameters of Axi Master Bus Interface M00_AXIS
    C_M00_AXIS_TDATA_WIDTH : integer := 64);

  port (

    -- Ports of Axi Slave Bus Interface S00_AXI
    s00_axi_aclk    : in  std_logic;
    s00_axi_aresetn : in  std_logic;
    s00_axi_awaddr  : in  std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
    s00_axi_awprot  : in  std_logic_vector(2 downto 0);
    s00_axi_awvalid : in  std_logic;
    s00_axi_awready : out std_logic;
    s00_axi_wdata   : in  std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
    s00_axi_wstrb   : in  std_logic_vector((C_S00_AXI_DATA_WIDTH/8)-1 downto 0);
    s00_axi_wvalid  : in  std_logic;
    s00_axi_wready  : out std_logic;
    s00_axi_bresp   : out std_logic_vector(1 downto 0);
    s00_axi_bvalid  : out std_logic;
    s00_axi_bready  : in  std_logic;
    s00_axi_araddr  : in  std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
    s00_axi_arprot  : in  std_logic_vector(2 downto 0);
    s00_axi_arvalid : in  std_logic;
    s00_axi_arready : out std_logic;
    s00_axi_rdata   : out std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
    s00_axi_rresp   : out std_logic_vector(1 downto 0);
    s00_axi_rvalid  : out std_logic;
    s00_axi_rready  : in  std_logic;

    -- Ports of Axi Slave Bus Interface S00_AXIS
    s00_axis_aclk    : in  std_logic;
    s00_axis_aresetn : in  std_logic;
    s00_axis_tready  : out std_logic;
    s00_axis_tdata   : in  std_logic_vector(C_S00_AXIS_TDATA_WIDTH-1 downto 0);
    s00_axis_tstrb   : in  std_logic_vector((C_S00_AXIS_TDATA_WIDTH/8)-1 downto 0);
    s00_axis_tlast   : in  std_logic;
    s00_axis_tvalid  : in  std_logic;

    -- Ports of Axi Master Bus Interface M00_AXIS
    m00_axis_aclk    : in  std_logic;
    m00_axis_aresetn : in  std_logic;
    m00_axis_tvalid  : out std_logic;
    m00_axis_tdata   : out std_logic_vector(C_M00_AXIS_TDATA_WIDTH-1 downto 0);
    m00_axis_tstrb   : out std_logic_vector((C_M00_AXIS_TDATA_WIDTH/8)-1 downto 0);
    m00_axis_tlast   : out std_logic;
    m00_axis_tready  : in  std_logic
    );
end ev_cam_corner_detector_fast_v4_0;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              Wires up the full FAST corner detection flow:
--!              1. AXI-Lite (config registers)
--!              2. AXI-Stream slave (event input)
--!              3. Event decoder (extract x/y/pol/timestamp from stream)
--!              4. Event history BRAMs (dual-bank)
--!              5. FAST core logic
--!              6. Corner BRAM storage
--!              7. Output stream manager and AXI-Stream master interface
----------------------------------------------------------------------------------
architecture arch_imp of ev_cam_corner_detector_fast_v4_0 is

  -- component declaration
  component ev_cam_corner_detector_fast_v4_0_S00_AXI is
    generic (
      C_S_AXI_DATA_WIDTH : integer := 32;
      C_S_AXI_ADDR_WIDTH : integer := 4
      );
    port (
      reg_0 : out std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);
      reg_1 : out std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);
      reg_2 : out std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);
      reg_3 : out std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);

      S_AXI_ACLK    : in  std_logic;
      S_AXI_ARESETN : in  std_logic;
      S_AXI_AWADDR  : in  std_logic_vector(C_S_AXI_ADDR_WIDTH-1 downto 0);
      S_AXI_AWPROT  : in  std_logic_vector(2 downto 0);
      S_AXI_AWVALID : in  std_logic;
      S_AXI_AWREADY : out std_logic;
      S_AXI_WDATA   : in  std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);
      S_AXI_WSTRB   : in  std_logic_vector((C_S_AXI_DATA_WIDTH/8)-1 downto 0);
      S_AXI_WVALID  : in  std_logic;
      S_AXI_WREADY  : out std_logic;
      S_AXI_BRESP   : out std_logic_vector(1 downto 0);
      S_AXI_BVALID  : out std_logic;
      S_AXI_BREADY  : in  std_logic;
      S_AXI_ARADDR  : in  std_logic_vector(C_S_AXI_ADDR_WIDTH-1 downto 0);
      S_AXI_ARPROT  : in  std_logic_vector(2 downto 0);
      S_AXI_ARVALID : in  std_logic;
      S_AXI_ARREADY : out std_logic;
      S_AXI_RDATA   : out std_logic_vector(C_S_AXI_DATA_WIDTH-1 downto 0);
      S_AXI_RRESP   : out std_logic_vector(1 downto 0);
      S_AXI_RVALID  : out std_logic;
      S_AXI_RREADY  : in  std_logic
      );
  end component ev_cam_corner_detector_fast_v4_0_S00_AXI;

  component ev_cam_corner_detector_fast_v4_0_S00_AXIS is
    generic (
      C_S_AXIS_TDATA_WIDTH : integer := 64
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
  end component ev_cam_corner_detector_fast_v4_0_S00_AXIS;

  component ev_cam_corner_detector_fast_v4_0_M00_AXIS is
    generic (
      stream_limit         : integer := 256;
      C_M_AXIS_TDATA_WIDTH : integer := 64
      );
    port (
      trigger   : in  std_logic;
      BRAM_addr : out std_logic_vector (7 downto 0);
      BRAM_dout : in  std_logic_vector (63 downto 0);

      M_AXIS_ACLK    : in  std_logic;
      M_AXIS_ARESETN : in  std_logic;
      M_AXIS_TVALID  : out std_logic;
      M_AXIS_TDATA   : out std_logic_vector(C_M_AXIS_TDATA_WIDTH-1 downto 0);
      M_AXIS_TSTRB   : out std_logic_vector((C_M_AXIS_TDATA_WIDTH/8)-1 downto 0);
      M_AXIS_TLAST   : out std_logic;
      M_AXIS_TREADY  : in  std_logic
      );
  end component ev_cam_corner_detector_fast_v4_0_M00_AXIS;


  component fast_corner_detector is

    generic (min_inner_streak_length : integer := 3;
             max_inner_streak_length : integer := 6;
             min_outer_streak_length : integer := 4;
             max_outer_streak_length : integer := 8
             );

    port (clk : in std_logic;
          rst : in std_logic;

          reg_0 : in std_logic_vector (31 downto 0);
          reg_1 : in std_logic_vector (31 downto 0);
          reg_2 : in std_logic_vector (31 downto 0);
          reg_3 : in std_logic_vector (31 downto 0);

          x         : in std_logic_vector (8 downto 0);
          y         : in std_logic_vector (8 downto 0);
          pol       : in std_logic_vector (1 downto 0);
          timestamp : in std_logic_vector (31 downto 0);

          new_event : in  std_logic;
          ready     : out std_logic;

          m_wea_1   : out std_logic_vector(0 downto 0);
          m_addra_1 : out std_logic_vector(15 downto 0);
          m_douta_1 : out std_logic_vector(31 downto 0);
          m_dina_1  : in  std_logic_vector(31 downto 0);
          m_web_1   : out std_logic_vector(0 downto 0);
          m_addrb_1 : out std_logic_vector(15 downto 0);
          m_doutb_1 : out std_logic_vector(31 downto 0);
          m_dinb_1  : in  std_logic_vector(31 downto 0);

          m_wea_2   : out std_logic_vector(0 downto 0);
          m_addra_2 : out std_logic_vector(15 downto 0);
          m_douta_2 : out std_logic_vector(31 downto 0);
          m_dina_2  : in  std_logic_vector(31 downto 0);
          m_web_2   : out std_logic_vector(0 downto 0);
          m_addrb_2 : out std_logic_vector(15 downto 0);
          m_doutb_2 : out std_logic_vector(31 downto 0);
          m_dinb_2  : in  std_logic_vector(31 downto 0);

          corner_data  : out std_logic_vector (63 downto 0);
          found_corner : out std_logic);

  end component fast_corner_detector;

  component ev_dec is
    port (data_in   : in  std_logic_vector (63 downto 0);
          x         : out std_logic_vector (8 downto 0);
          y         : out std_logic_vector (8 downto 0);
          pol       : out std_logic_vector (1 downto 0);
          timestamp : out std_logic_vector (31 downto 0));
  end component ev_dec;

  component BRAM_events is
    port (
      clka_1  : in  std_logic;
      wea_1   : in  std_logic_vector(0 downto 0);
      addra_1 : in  std_logic_vector(15 downto 0);
      dina_1  : in  std_logic_vector(31 downto 0);
      douta_1 : out std_logic_vector(31 downto 0);
      clkb_1  : in  std_logic;
      web_1   : in  std_logic_vector(0 downto 0);
      addrb_1 : in  std_logic_vector(15 downto 0);
      dinb_1  : in  std_logic_vector(31 downto 0);
      doutb_1 : out std_logic_vector(31 downto 0);

      clka_2  : in  std_logic;
      wea_2   : in  std_logic_vector(0 downto 0);
      addra_2 : in  std_logic_vector(15 downto 0);
      dina_2  : in  std_logic_vector(31 downto 0);
      douta_2 : out std_logic_vector(31 downto 0);
      clkb_2  : in  std_logic;
      web_2   : in  std_logic_vector(0 downto 0);
      addrb_2 : in  std_logic_vector(15 downto 0);
      dinb_2  : in  std_logic_vector(31 downto 0);
      doutb_2 : out std_logic_vector(31 downto 0)

      );
  end component BRAM_events;

  component BRAM_corners is
    port (
      clka  : in  std_logic;
      wea   : in  std_logic_vector(0 downto 0);
      addra : in  std_logic_vector(7 downto 0);
      dina  : in  std_logic_vector(63 downto 0);
      douta : out std_logic_vector(63 downto 0);
      clkb  : in  std_logic;
      web   : in  std_logic_vector(0 downto 0);
      addrb : in  std_logic_vector(7 downto 0);
      dinb  : in  std_logic_vector(63 downto 0);
      doutb : out std_logic_vector(63 downto 0)
      );
  end component BRAM_corners;

  component out_stream_mngr is
    generic (limit : integer := 256);
    port(
      clk     : in  std_logic;
      rst     : in  std_logic;
      trigger : out std_logic;
      we      : in  std_logic;
      addr    : out std_logic_vector (7 downto 0)
      );
  end component out_stream_mngr;

  --------------------------------------------------------------------------------
  -- @signals: Signals definition
  --------------------------------------------------------------------------------

  signal reg_0, reg_1, reg_2, reg_3 : std_logic_vector (31 downto 0);
  signal s_x, s_y                   : std_logic_vector (8 downto 0);
  signal s_pol                      : std_logic_vector (1 downto 0);
  signal s_timestamp                : std_logic_vector (31 downto 0);
  signal s_ready, ready             : std_logic;

  signal m_wea_1, m_wea_2     : std_logic_vector(0 downto 0);
  signal m_addra_1, m_addra_2 : std_logic_vector(15 downto 0);
  signal m_douta_1, m_douta_2 : std_logic_vector(31 downto 0);
  signal m_dina_1, m_dina_2   : std_logic_vector(31 downto 0);
  signal m_web_1, m_web_2     : std_logic_vector(0 downto 0);
  signal m_addrb_1, m_addrb_2 : std_logic_vector(15 downto 0);
  signal m_doutb_1, m_doutb_2 : std_logic_vector(31 downto 0);
  signal m_dinb_1, m_dinb_2   : std_logic_vector(31 downto 0);

  signal m_wea_corner   : std_logic_vector(0 downto 0);
  signal m_addra_corner : std_logic_vector(7 downto 0);
  signal m_douta_corner : std_logic_vector(63 downto 0);
  signal m_dina_corner  : std_logic_vector(63 downto 0);
  signal m_web_corner   : std_logic_vector(0 downto 0);
  signal m_addrb_corner : std_logic_vector(7 downto 0);
  signal m_doutb_corner : std_logic_vector(63 downto 0);
  signal m_dinb_corner  : std_logic_vector(63 downto 0);

  signal s_found_corner : std_logic;
  signal s_new_event    : std_logic;

  signal s_s00_axis_tready : std_logic;

  signal s_corner_data : std_logic_vector (63 downto 0);

  signal s_stream_trigger : std_logic;

begin

  --------------------------------------------------------------------------------
-- @outputs: Output signals assignment
--------------------------------------------------------------------------------

  s00_axis_tready <= s_s00_axis_tready and ready;

-- Instantiation of Axi Bus Interface S00_AXI
  ev_cam_corner_detector_fast_v4_0_S00_AXI_inst : ev_cam_corner_detector_fast_v4_0_S00_AXI
    generic map (
      C_S_AXI_DATA_WIDTH => C_S00_AXI_DATA_WIDTH,
      C_S_AXI_ADDR_WIDTH => C_S00_AXI_ADDR_WIDTH
      )
    port map (
      reg_0 => reg_0,
      reg_1 => reg_1,
      reg_2 => reg_2,
      reg_3 => reg_3,

      S_AXI_ACLK    => s00_axi_aclk,
      S_AXI_ARESETN => s00_axi_aresetn,
      S_AXI_AWADDR  => s00_axi_awaddr,
      S_AXI_AWPROT  => s00_axi_awprot,
      S_AXI_AWVALID => s00_axi_awvalid,
      S_AXI_AWREADY => s00_axi_awready,
      S_AXI_WDATA   => s00_axi_wdata,
      S_AXI_WSTRB   => s00_axi_wstrb,
      S_AXI_WVALID  => s00_axi_wvalid,
      S_AXI_WREADY  => s00_axi_wready,
      S_AXI_BRESP   => s00_axi_bresp,
      S_AXI_BVALID  => s00_axi_bvalid,
      S_AXI_BREADY  => s00_axi_bready,
      S_AXI_ARADDR  => s00_axi_araddr,
      S_AXI_ARPROT  => s00_axi_arprot,
      S_AXI_ARVALID => s00_axi_arvalid,
      S_AXI_ARREADY => s00_axi_arready,
      S_AXI_RDATA   => s00_axi_rdata,
      S_AXI_RRESP   => s00_axi_rresp,
      S_AXI_RVALID  => s00_axi_rvalid,
      S_AXI_RREADY  => s00_axi_rready
      );

-- Instantiation of Axi Bus Interface S00_AXIS
  ev_cam_corner_detector_fast_v4_0_S00_AXIS_inst : ev_cam_corner_detector_fast_v4_0_S00_AXIS
    generic map (
      C_S_AXIS_TDATA_WIDTH => C_S00_AXIS_TDATA_WIDTH
      )
    port map (
      S_AXIS_ACLK    => s00_axis_aclk,
      S_AXIS_ARESETN => s00_axis_aresetn,
      S_AXIS_TREADY  => s_s00_axis_tready,
      S_AXIS_TDATA   => s00_axis_tdata,
      S_AXIS_TSTRB   => s00_axis_tstrb,
      S_AXIS_TLAST   => s00_axis_tlast,
      S_AXIS_TVALID  => s00_axis_tvalid
      );

-- Instantiation of Axi Bus Interface M00_AXIS
  ev_cam_corner_detector_fast_v4_0_M00_AXIS_inst : ev_cam_corner_detector_fast_v4_0_M00_AXIS
    generic map (
      stream_limit         => corner_stream_size,
      C_M_AXIS_TDATA_WIDTH => C_M00_AXIS_TDATA_WIDTH
      )
    port map (
      trigger        => s_stream_trigger,
      BRAM_addr      => m_addrb_corner,
      BRAM_dout      => m_dinb_corner,
      M_AXIS_ACLK    => m00_axis_aclk,
      M_AXIS_ARESETN => m00_axis_aresetn,
      M_AXIS_TVALID  => m00_axis_tvalid,
      M_AXIS_TDATA   => m00_axis_tdata,
      M_AXIS_TSTRB   => m00_axis_tstrb,
      M_AXIS_TLAST   => m00_axis_tlast,
      M_AXIS_TREADY  => m00_axis_tready
      );

  s_new_event <= (s00_axis_tvalid and ready);

  -- Add user logic here
  fast_corner_detector_inst : fast_corner_detector

    generic map (min_inner_streak_length => min_inner_streak_length,
                 max_inner_streak_length => max_inner_streak_length,
                 min_outer_streak_length => min_outer_streak_length,
                 max_outer_streak_length => max_outer_streak_length
                 )

    port map (clk => s00_axis_aclk,
              rst => s00_axis_aresetn,

              reg_0 => reg_0,
              reg_1 => reg_1,
              reg_2 => reg_2,
              reg_3 => reg_3,

              x         => s_x,
              y         => s_y,
              pol       => s_pol,
              timestamp => s_timestamp,

              new_event => s_new_event,
              ready     => ready,

              m_wea_1   => m_wea_1,
              m_addra_1 => m_addra_1,
              m_douta_1 => m_douta_1,
              m_dina_1  => m_dina_1,
              m_web_1   => m_web_1,
              m_addrb_1 => m_addrb_1,
              m_doutb_1 => m_doutb_1,
              m_dinb_1  => m_dinb_1,

              m_wea_2   => m_wea_2,
              m_addra_2 => m_addra_2,
              m_douta_2 => m_douta_2,
              m_dina_2  => m_dina_2,
              m_web_2   => m_web_2,
              m_addrb_2 => m_addrb_2,
              m_doutb_2 => m_doutb_2,
              m_dinb_2  => m_dinb_2,


              corner_data  => s_corner_data,
              found_corner => s_found_corner
              );



  ev_dec_inst : ev_dec
    port map (
      data_in   => s00_axis_tdata,
      x         => s_x,
      y         => s_y,
      pol       => s_pol,
      timestamp => s_timestamp
      );

  BRAM_events_inst : BRAM_events
    port map (
      clka_1  => s00_axis_aclk,
      wea_1   => m_wea_1,
      addra_1 => m_addra_1,
      dina_1  => m_douta_1,
      douta_1 => m_dina_1,
      clkb_1  => s00_axis_aclk,
      web_1   => m_web_1,
      addrb_1 => m_addrb_1,
      dinb_1  => m_doutb_1,
      doutb_1 => m_dinb_1,

      clka_2  => s00_axis_aclk,
      wea_2   => m_wea_2,
      addra_2 => m_addra_2,
      dina_2  => m_douta_2,
      douta_2 => m_dina_2,
      clkb_2  => s00_axis_aclk,
      web_2   => m_web_2,
      addrb_2 => m_addrb_2,
      dinb_2  => m_doutb_2,
      doutb_2 => m_dinb_2
      );


  BRAM_corners_inst : BRAM_corners
    port map (
      clka   => s00_axis_aclk,
      wea(0) => s_found_corner,
      addra  => m_addra_corner,
      dina   => s_corner_data,
      douta  => m_dina_corner,
      clkb   => s00_axis_aclk,
      web    => "0",
      addrb  => m_addrb_corner,
      dinb   => (others => '0'),
      doutb  => m_dinb_corner
      );
  out_stream_mngr_inst : out_stream_mngr
    generic map(limit => corner_stream_size)
    port map(
      trigger => s_stream_trigger,
      clk     => s00_axis_aclk,
      rst     => s00_axis_aresetn,
      we      => s_found_corner,
      addr    => m_addra_corner
      );

end arch_imp;








