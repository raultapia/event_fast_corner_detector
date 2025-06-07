# FPGA Modules — Event-Based Corner Detector (VHDL)

Author: Rodrigo Gordillo Durán  
Date: June 2, 2025

---

##  Overview

This module implements the FAST corner detection algorithm entirely in VHDL for real-time event-based vision processing. 

---

##  Highlights

- VHDL pipeline for evaluating arc patterns and streaks
- AXI-Stream interfaces for seamless integration with DMA
- BRAM-based event buffering
- Modular design for logic simulation and synthesis

---

##  Code Layout

- **event_fast_corner_detector/**: Core logic for event processing and corner detection  
- **axi_dma_wrapper/**: DMA-compatible interface logic
