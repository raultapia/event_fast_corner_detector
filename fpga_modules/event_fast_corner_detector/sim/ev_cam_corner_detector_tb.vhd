----------------------------------------------------------------------------------
--! @file        ev_cam_corner_detector_fast_v4_0_tb.vhd
--! @brief       Testbench for the EV Cam Corner Detector Module (Fast V4.0)
--! @details
--!              This testbench instantiates the DUT (`ev_cam_corner_detector_fast_v4_0`) and simulates
--!              its behavior by reading event data from a file and sending it over the AXI Stream interface.
--!
--!              It includes full initialization for AXI-Lite, AXI-Stream slave and master interfaces.
--!
--! @author      Rodrigo Gordillo Durán    
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

use IEEE.NUMERIC_STD.ALL;

use ieee.std_logic_textio.all;

library std;
use std.textio.all;

----------------------------------------------------------------------------------
--! @brief 		Entity declaration for the EV Cam Corner Detector Testbench
--! @details
--!              **Generics:**
--!                  - corner_stream_size: Max number of corners per stream cycle
--!                  - min/max inner/outer streak lengths: FAST tuning parameters
--!                  - AXI interface widths
--!
--! 				This testbench is designed to validate the functionality of the `ev_cam_corner_detector_fast_v4_0`
--! 				hardware module. It simulates event-based data inputs via AXI-Stream, drives AXI-Lite control interfaces,
--! 				and monitors the output AXI-Stream containing detected corners.
----------------------------------------------------------------------------------
entity ev_cam_corner_detector_fast_v4_0_tb is
    generic (
            corner_stream_size : integer :=8;
            min_inner_streak_length : INTEGER:=3;
            max_inner_streak_length : INTEGER:=6;
            min_outer_streak_length : INTEGER:=4;
            max_outer_streak_length : INTEGER:=8;

            -- Parameters of Axi Slave Bus Interface S00_AXI
            C_S00_AXI_DATA_WIDTH	: integer	:= 32;
            C_S00_AXI_ADDR_WIDTH	: integer	:= 4;
    
            -- Parameters of Axi Slave Bus Interface S00_AXIS
            C_S00_AXIS_TDATA_WIDTH	: integer	:= 64;
    
            -- Parameters of Axi Master Bus Interface M00_AXIS
            C_M00_AXIS_TDATA_WIDTH	: integer	:= 64);
end ev_cam_corner_detector_fast_v4_0_tb;

----------------------------------------------------------------------------------
--! @brief       Architecture definition of the module
--! @details
--! 			 Implements the behavioral simulation of the DUT by:
--!   				- Driving the AXI-Lite and AXI-Stream interfaces
--!   				- Feeding the DUT with event data from a file
--!   				- Monitoring output for detected corner events
--!   				- Generating all necessary clocks and resets
----------------------------------------------------------------------------------
architecture Behavioral of ev_cam_corner_detector_fast_v4_0_tb is

		signal s00_axi_aclk	: std_logic := '0';
		signal s00_axi_aresetn	: std_logic;
		signal s00_axi_awaddr	: std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
		signal s00_axi_awprot	: std_logic_vector(2 downto 0);
		signal s00_axi_awvalid	: std_logic;
		signal s00_axi_awready	: std_logic;
		signal s00_axi_wdata	: std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
		signal s00_axi_wstrb	: std_logic_vector((C_S00_AXI_DATA_WIDTH/8)-1 downto 0);
		signal s00_axi_wvalid	: std_logic;
		signal s00_axi_wready	: std_logic;
		signal s00_axi_bresp	: std_logic_vector(1 downto 0);
		signal s00_axi_bvalid	: std_logic;
		signal s00_axi_bready	: std_logic;
		signal s00_axi_araddr	: std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
		signal s00_axi_arprot	: std_logic_vector(2 downto 0);
		signal s00_axi_arvalid	: std_logic;
		signal s00_axi_arready	: std_logic;
		signal s00_axi_rdata	: std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
		signal s00_axi_rresp	: std_logic_vector(1 downto 0);
		signal s00_axi_rvalid	: std_logic;
		signal s00_axi_rready	: std_logic;

		-- Ports of Axi Slave Bus Interface S00_AXIS
		signal s00_axis_aclk	: std_logic := '0';
		signal s00_axis_aresetn	: std_logic;
		signal s00_axis_tready	: std_logic;
		signal s00_axis_tdata	: std_logic_vector(C_S00_AXIS_TDATA_WIDTH-1 downto 0);
		signal s00_axis_tstrb	: std_logic_vector((C_S00_AXIS_TDATA_WIDTH/8)-1 downto 0);
		signal s00_axis_tlast	: std_logic;
		signal s00_axis_tvalid	: std_logic;

		-- Ports of Axi Master Bus Interface M00_AXIS
		signal m00_axis_aclk	: std_logic := '0';
		signal m00_axis_aresetn	: std_logic;
		signal m00_axis_tvalid	: std_logic;
		signal m00_axis_tdata	: std_logic_vector(C_M00_AXIS_TDATA_WIDTH-1 downto 0);
		signal m00_axis_tstrb	: std_logic_vector((C_M00_AXIS_TDATA_WIDTH/8)-1 downto 0);
		signal m00_axis_tlast	: std_logic;
		signal m00_axis_tready	: std_logic;


    component ev_cam_corner_detector_fast_v4_0 is
	generic (
		-- Users to add parameters here
        corner_stream_size : integer :=256;
        min_inner_streak_length : INTEGER:=3;
        max_inner_streak_length : INTEGER:=6;
        min_outer_streak_length : INTEGER:=4;
        max_outer_streak_length : INTEGER:=8;

		-- Parameters of Axi Slave Bus Interface S00_AXI
		C_S00_AXI_DATA_WIDTH	: integer	:= 32;
		C_S00_AXI_ADDR_WIDTH	: integer	:= 4;

		-- Parameters of Axi Slave Bus Interface S00_AXIS
		C_S00_AXIS_TDATA_WIDTH	: integer	:= 64;

		-- Parameters of Axi Master Bus Interface M00_AXIS
		C_M00_AXIS_TDATA_WIDTH	: integer	:= 64);

	port (

		-- Ports of Axi Slave Bus Interface S00_AXI
		s00_axi_aclk	: in std_logic;
		s00_axi_aresetn	: in std_logic;
		s00_axi_awaddr	: in std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
		s00_axi_awprot	: in std_logic_vector(2 downto 0);
		s00_axi_awvalid	: in std_logic;
		s00_axi_awready	: out std_logic;
		s00_axi_wdata	: in std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
		s00_axi_wstrb	: in std_logic_vector((C_S00_AXI_DATA_WIDTH/8)-1 downto 0);
		s00_axi_wvalid	: in std_logic;
		s00_axi_wready	: out std_logic;
		s00_axi_bresp	: out std_logic_vector(1 downto 0);
		s00_axi_bvalid	: out std_logic;
		s00_axi_bready	: in std_logic;
		s00_axi_araddr	: in std_logic_vector(C_S00_AXI_ADDR_WIDTH-1 downto 0);
		s00_axi_arprot	: in std_logic_vector(2 downto 0);
		s00_axi_arvalid	: in std_logic;
		s00_axi_arready	: out std_logic;
		s00_axi_rdata	: out std_logic_vector(C_S00_AXI_DATA_WIDTH-1 downto 0);
		s00_axi_rresp	: out std_logic_vector(1 downto 0);
		s00_axi_rvalid	: out std_logic;
		s00_axi_rready	: in std_logic;

		-- Ports of Axi Slave Bus Interface S00_AXIS (Events)
		s00_axis_aclk	: in std_logic;
		s00_axis_aresetn	: in std_logic;
		s00_axis_tready	: out std_logic;
		s00_axis_tdata	: in std_logic_vector(C_S00_AXIS_TDATA_WIDTH-1 downto 0);
		s00_axis_tstrb	: in std_logic_vector((C_S00_AXIS_TDATA_WIDTH/8)-1 downto 0);
		s00_axis_tlast	: in std_logic;
		s00_axis_tvalid	: in std_logic;

		-- Ports of Axi Master Bus Interface M00_AXIS (Corners)
		m00_axis_aclk	: in std_logic;
		m00_axis_aresetn	: in std_logic;
		m00_axis_tvalid	: out std_logic;
		m00_axis_tdata	: out std_logic_vector(C_M00_AXIS_TDATA_WIDTH-1 downto 0);
		m00_axis_tstrb	: out std_logic_vector((C_M00_AXIS_TDATA_WIDTH/8)-1 downto 0);
		m00_axis_tlast	: out std_logic;
		m00_axis_tready	: in std_logic
	);
end component ev_cam_corner_detector_fast_v4_0;

	-- Clock period definition
    constant clockPeriod : time := 10 ns; 
	-- Input event file
    constant v_file : string := "";
    
begin
	-- DUT instantiation
    DUT: ev_cam_corner_detector_fast_v4_0
        generic map ( corner_stream_size => corner_stream_size,
        min_inner_streak_length => min_inner_streak_length,
        max_inner_streak_length => max_inner_streak_length,
        min_outer_streak_length => min_outer_streak_length,
        max_outer_streak_length => max_outer_streak_length)
        
        port map (
        
            -- Ports of Axi Slave Bus Interface S00_AXI
            s00_axi_aclk	=> s00_axi_aclk,
            s00_axi_aresetn	=> s00_axi_aresetn,
            s00_axi_awaddr	=> s00_axi_awaddr,
            s00_axi_awprot	=> s00_axi_awprot,
            s00_axi_awvalid	=> s00_axi_awvalid,
            s00_axi_awready	=> s00_axi_awready,
            s00_axi_wdata	=> s00_axi_wdata,
            s00_axi_wstrb	=> s00_axi_wstrb,
            s00_axi_wvalid	=> s00_axi_wvalid,
            s00_axi_wready	=> s00_axi_wready,
            s00_axi_bresp	=> s00_axi_bresp,
            s00_axi_bvalid	=> s00_axi_bvalid,
            s00_axi_bready	=> s00_axi_bready,
            s00_axi_araddr	=> s00_axi_araddr,
            s00_axi_arprot	=> s00_axi_arprot,
            s00_axi_arvalid	=> s00_axi_arvalid,
            s00_axi_arready	=> s00_axi_arready,
            s00_axi_rdata	=> s00_axi_rdata,
            s00_axi_rresp	=> s00_axi_rresp,
            s00_axi_rvalid	=> s00_axi_rvalid,
            s00_axi_rready	=> s00_axi_rready,
    
            -- Ports of Axi Slave Bus Interface S00_AXIS
            s00_axis_aclk	=> s00_axis_aclk,
            s00_axis_aresetn	=> s00_axis_aresetn,
            s00_axis_tready	=> s00_axis_tready,
            s00_axis_tdata	=> s00_axis_tdata, 
            s00_axis_tstrb	=> s00_axis_tstrb,
            s00_axis_tlast	=> s00_axis_tlast,
            s00_axis_tvalid	=> s00_axis_tvalid,
    
            -- Ports of Axi Master Bus Interface M00_AXIS
            m00_axis_aclk	=> m00_axis_aclk,
            m00_axis_aresetn	=> m00_axis_aresetn,
            m00_axis_tvalid	=> m00_axis_tvalid,
            m00_axis_tdata	=> m00_axis_tdata,
            m00_axis_tstrb	=> m00_axis_tstrb,
            m00_axis_tlast	=> m00_axis_tlast,
            m00_axis_tready	=> m00_axis_tready
        
        );
    
	--! @brief Clock generation
    s00_axi_aclk <= not s00_axi_aclk after clockPeriod/2;
    s00_axis_aclk <= not s00_axis_aclk after clockPeriod/2;
    m00_axis_aclk <= not m00_axis_aclk after clockPeriod/2;
    
    --! @brief Stimulus process
    stimuli : process

    file  open_v_file   : text open read_mode is v_file;
    variable in_line : line;
    variable good : boolean;
    variable s_data : bit_vector (63 downto 0); -- x event coordinate 
    
    
  begin
    
		s00_axi_aresetn	<= '0';
		s00_axi_awaddr	<= (others => '0');
		s00_axi_awprot	<= (others => '0');
		s00_axi_awvalid	<= '0';
		s00_axi_wdata	<= (others => '0');
		s00_axi_wstrb	<= (others => '1');
		s00_axi_wvalid	<= '0';
		s00_axi_bready	<= '0';
		s00_axi_araddr	<= (others => '0');
		s00_axi_arprot	<= (others => '0');
		s00_axi_arvalid	<= '0';
		s00_axi_rready	<= '0';

		-- Ports of Axi Slave Bus Interface S00_AXIS
		s00_axis_aresetn	<= '0';
		s00_axis_tdata	<= (others => '0');
		s00_axis_tstrb	<= (others => '1');
		s00_axis_tlast	<= '1';
		s00_axis_tvalid	<= '0';

		-- Ports of Axi Master Bus Interface M00_AXIS
		m00_axis_aresetn	<= '0';
		m00_axis_tready	<= '1'; -- Output fifo is always ready
				

    wait for 10 * clockPeriod;
    
        s00_axis_aresetn	<= '1';
        m00_axis_aresetn	<= '1';
        
        
    wait for 2 * clockPeriod;
    
    while not endfile(open_v_file) loop
        readline(open_v_file, in_line);
        if in_line.all'length = 0 or in_line.all(1) = '#' then       
            next;
        end if;
        
        read(in_line, s_data);
         
        s00_axis_tdata	<= to_stdlogicvector(s_data);
         
        s00_axis_tvalid	<= '1';
        
        wait for 2 * clockPeriod;
        
        s00_axis_tvalid	<= '0';   
        wait for 8 * clockPeriod;
            
    end loop;
    
    
    
      file_close(open_v_file);
        
        
    wait;
  end process;
    
end Behavioral;














