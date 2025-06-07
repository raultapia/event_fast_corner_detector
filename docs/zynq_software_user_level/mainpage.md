# User-Level Software — Event Streaming & Control (C++)

Author: Rodrigo Gordillo Durán  
Date: June 2, 2025

---

##  Overview

This component runs on the ARM cores of the Zynq MPSoC and handles user-level event processing, DMA configuration, and optionally simulates a camera input stream.

---

##  Highlights

- Interface with DMA kernel module
- Stream data to/from PL corner detector
- Optional event camera emulation and file-based input
- Control system for debugging and visualization

---

##  Code Layout

- **src/**: Event parsing and server logic  
- **include/**: DMA driver API, camera interfaces, data structures  
- **data_files/**: Simulated input events (if not using a live camera)

