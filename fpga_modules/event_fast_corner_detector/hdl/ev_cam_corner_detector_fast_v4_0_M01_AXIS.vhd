----------------------------------------------------------------------------------
--! @file        ev_cam_corner_detector_fast_v4_0_M00_AXIS.vhd
--! @brief       AXI4-Stream Master Interface for Outputting Corner Events
--! @details     
--!              This module reads 64-bit corner event data from BRAM and streams it
--!              over an AXI4-Stream master interface. The stream is initiated by a
--!              rising `trigger` signal and transmits up to `stream_limit` entries.
--!
--!              A simple two-state FSM controls the transmission, asserting `TVALID`
--!              during active transfer and `TLAST` on the final data word.
--!
--! @author      Rodrigo Gordillo Durán    
---------------------------------------------------------------------------------- 

library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

----------------------------------------------------------------------------------
--! @brief       AXI4-Stream Master Interface
--! @details
--!              **Generics:**
--!               - stream_limit: Maximum number of events to transmit per trigger (default: 256)
--!               - C_M_AXIS_TDATA_WIDTH: Width of AXI data bus (default: 64)
--!
--!              **User Inputs:**
--!               - trigger: Initiates a new data stream from address 0
--!               - BRAM_dout: 64-bit data word from BRAM at current address
--!
--!              **User Outputs:**
--!               - BRAM_addr: Address for reading event data from BRAM
--!
--!              **AXI4-Stream Outputs:**
--!               - M_AXIS_TVALID: High when data is valid for transmission
--!               - M_AXIS_TDATA: 64-bit data output
--!               - M_AXIS_TSTRB: Byte enable mask (all ones)
--!               - M_AXIS_TLAST: High on final word in stream
--!
--!              **AXI4-Stream Inputs:**
--!               - M_AXIS_ACLK: Clock signal
--!               - M_AXIS_ARESETN: Active-low reset
--!               - M_AXIS_TREADY: High when downstream is ready to accept data
----------------------------------------------------------------------------------

entity ev_cam_corner_detector_fast_v4_0_M00_AXIS is
  generic (
    stream_limit : integer := 256;

    -- Width of S_AXIS address bus. The slave accepts the read and write addresses of width C_M_AXIS_TDATA_WIDTH.
    C_M_AXIS_TDATA_WIDTH : integer := 64
    );
  port (
    trigger        : in  std_logic;
    BRAM_addr      : out std_logic_vector (7 downto 0);
    BRAM_dout      : in  std_logic_vector (63 downto 0);
    -- Global ports
    M_AXIS_ACLK    : in  std_logic;
    -- 
    M_AXIS_ARESETN : in  std_logic;
    -- Master Stream Ports. TVALID indicates that the master is driving a valid transfer, A transfer takes place when both TVALID and TREADY are asserted. 
    M_AXIS_TVALID  : out std_logic;
    -- TDATA is the primary payload that is used to provide the data that is passing across the interface from the master.
    M_AXIS_TDATA   : out std_logic_vector(C_M_AXIS_TDATA_WIDTH-1 downto 0);
    -- TSTRB is the byte qualifier that indicates whether the content of the associated byte of TDATA is processed as a data byte or a position byte.
    M_AXIS_TSTRB   : out std_logic_vector((C_M_AXIS_TDATA_WIDTH/8)-1 downto 0);
    -- TLAST indicates the boundary of a packet.
    M_AXIS_TLAST   : out std_logic;
    -- TREADY indicates that the slave can accept a transfer in the current cycle.
    M_AXIS_TREADY  : in  std_logic
    );
end ev_cam_corner_detector_fast_v4_0_M00_AXIS;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--!              This architecture implements a two-state finite state machine to control
--!              data streaming over the AXI4-Stream interface:
--!
--!              **FSM States:**
--!              1. **IDLE**: Waits for the `trigger` signal. Clears internal counters and signals.
--!              2. **STREAMING**: Begins reading from BRAM, issuing `TVALID` when `TREADY` is high.
--!                 Continues until `stream_limit` is reached, then asserts `TLAST` 
--!                 and returns to IDLE.
--!
--!              **Additional Logic:**
--!                      - A short wait (`c_wait`) is used to delay TLAST assertion, ensuring final
--!                              handshake timing is respected.
--!                      - `BRAM_addr` is incremented with each transmitted word.
--!                      - `TSTRB` is fixed to all 1s, indicating full 64-bit data words.
--!
--!              This architecture ensures proper handshaking and flow control required by AXI4-Stream.
----------------------------------------------------------------------------------
architecture implementation of ev_cam_corner_detector_fast_v4_0_M00_AXIS is

  --------------------------------------------------------------------------------
  -- @types: Types definition: Possible tates 
  --------------------------------------------------------------------------------                                 
  type state is (IDLE,  -- This is the initial/idle state                    
                 STREAMING);

  --------------------------------------------------------------------------------
  -- @signals: Signals definition
  --------------------------------------------------------------------------------
  -- State variable                                                                 
  signal c_state, n_state : state;

  --streaming data valid
  signal c_axis_tvalid, n_axis_tvalid : std_logic;
  --Last of the streaming data 
  signal c_axis_tlast, n_axis_tlast   : std_logic;

  signal c_stream_data_out, n_stream_data_out : std_logic_vector(C_M_AXIS_TDATA_WIDTH-1 downto 0);

  signal c_addr, n_addr : unsigned (7 downto 0);
  signal c_wait, n_wait : unsigned (2 downto 0);

begin

  --------------------------------------------------------------------------------
  -- @outputs: Output signals assignment
  --------------------------------------------------------------------------------

  M_AXIS_TVALID <= c_axis_tvalid;
  M_AXIS_TDATA  <= c_stream_data_out;
  M_AXIS_TLAST  <= c_axis_tlast;
  M_AXIS_TSTRB  <= (others => '1');
  BRAM_addr     <= std_logic_vector(c_addr);

  --------------------------------------------------------------------------------
  -- @process sinc: Registers update
  --------------------------------------------------------------------------------
  sinc : process(M_AXIS_ACLK)
  begin
    if (rising_edge (M_AXIS_ACLK)) then
      if(M_AXIS_ARESETN = '0') then
        -- Synchronous reset (active low)                                                     
        c_state           <= IDLE;
        c_addr            <= (others => '0');
        c_wait            <= (others => '0');
        c_stream_data_out <= (others => '0');
        c_axis_tvalid     <= '0';
        c_axis_tlast      <= '0';

      else
        c_state           <= n_state;
        c_addr            <= n_addr;
        c_wait            <= n_wait;
        c_stream_data_out <= n_stream_data_out;
        c_axis_tvalid     <= n_axis_tvalid;
        c_axis_tlast      <= n_axis_tlast;
      end if;
    end if;
  end process;

  --------------------------------------------------------------------------------
  -- @process comb: Combinational logic
  --------------------------------------------------------------------------------
  comb : process(c_state, c_addr, c_wait, c_stream_data_out, trigger, M_AXIS_TREADY, BRAM_dout, c_axis_tvalid, c_axis_tlast)
  begin

    n_state           <= c_state;
    n_addr            <= c_addr;
    n_wait            <= c_wait;
    n_stream_data_out <= c_stream_data_out;
    n_axis_tvalid     <= c_axis_tvalid;
    n_axis_tlast      <= c_axis_tlast;

    case (c_state) is

      when IDLE =>
        n_state       <= IDLE;
        n_axis_tvalid <= '0';
        n_axis_tlast  <= '0';
        if (trigger = '1') then
          n_state <= STREAMING;
        end if;

      when STREAMING =>
        if (M_AXIS_TREADY = '1') then
          n_state           <= STREAMING;
          n_addr            <= c_addr + 1;
          n_stream_data_out <= BRAM_dout;

          if (to_integer(c_addr) >= 2) then
            n_axis_tvalid <= '1';
          end if;

          if (c_addr = stream_limit - 1) then
            n_wait <= c_wait + 1;
            n_addr <= c_addr;
            if (c_wait = "10") then
              n_addr       <= (others => '0');
              n_axis_tlast <= '1';
              n_state      <= IDLE;
              n_wait       <= (others => '0');
            end if;
          end if;
        else
          n_axis_tvalid <= '0';
          n_state       <= IDLE;
        end if;

      when others =>
        n_state <= IDLE;

    end case;
  end process;

end implementation;
