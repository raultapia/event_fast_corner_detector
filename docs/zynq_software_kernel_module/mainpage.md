# Kernel DMA Driver — AXI Stream Interface (C)

Author: Rodrigo Gordillo Durán  
Date: June 2, 2025

---

##  Overview

This Linux kernel module enables efficient communication between the Processing System (PS) and the FPGA via AXI-DMA. It manages physical memory buffers and synchronizes DMA transfers.

---

##  Highlights

- AXI-DMA streaming support for high-speed event data
- Device registration and interrupt handling
- IOCTL interface for user-space configuration

---

##  Code Layout

- **dma-driver-signal.c**: Core module logic  
- **my-axi-dma-driver.h**: IOCTL definitions and interface structures  


