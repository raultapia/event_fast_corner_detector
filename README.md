# GPP-FPGA Event-based FAST Corner Detector

Author: Rodrigo Gordillo Durán  
Date: June 2, 2025

---

## Overview

This project implements a high-performance, low-latency event-based corner detection system using a heterogeneous architecture composed of:

- A **General-Purpose Processor (GPP)** — for software coordination and control
- An **FPGA** — for parallel, high-throughput computation

It adapts the **FAST (Features from Accelerated Segment Test)** algorithm to process **asynchronous events** from neuromorphic vision sensors. This setup is ideal for **low-power, real-time computer vision tasks** in resource-constrained platforms like embedded systems or robotics.

---

## Motivation

Traditional frame-based vision systems struggle with latency and redundancy. Event cameras, however, provide:

- **High temporal resolution**
- **Low power consumption**
- **Low latency**

But event data is sparse and asynchronous, making it challenging to process efficiently in software. This project addresses this by leveraging FPGA parallelism for real-time performance.

---

## Software and Hardware Architecture

                      +----------------------------+
                      |        Event Camera        |
                      +-------------+--------------+
                                    |
                                    v
                      +-------------+--------------+
                      |   Zynq PS (GPP - ARM)      |
                      |                            |
                      |  - Camera Emulation/Driver |
                      |  - Event Preprocessing     |
                      |  - DMA Configuration       |
                      +-------------+--------------+
                                    |
                        AXI-DMA (via Kernel Driver)
                                    |
                      +-------------+--------------+
                      |       Programmable Logic   |
                      |          (FPGA)            |
                      |                            |
                      |  - FAST Corner Detector    |
                      |  - BRAM for Event Buffers  |
                      +-------------+--------------+
                                    |
                                    v
                      +-------------+--------------+
                      |   Display/Visualization    |
                      +----------------------------+

---

## Recommended Project Folder Structure

The root directory of the project is organized to clearly separate hardware, software, and deployment artifacts:

```
<project_folder_path>
│
├── hardware
│   ├── fpga_modules                       # VHDL code for custom IP block  
├── software
│   ├── display_software                   # Visualization client for result rendering
│   ├── zynq_software_kernel_module        # Linux kernel module (DMA driver)
│   └── zynq_software_user_level           # User-level application code
└── transfer_files
```

After following this guide, the full project directory should look like this:

```
<project_folder_path>
│
├── hardware
│   ├── fpga_modules                       # VHDL code for custom IP block  
│   ├── ev_cam_corner_detector_fast        # Vivado hardware design files
│   ├── ip_repo                            # Custom IP blocks for integration
│   ├── dtg_kv260_v0                       # Folder for overlay files generation  
├── software
│   ├── display_software                   # Visualization client for result rendering
│   ├── plnxevcam                          # Petalinux project directory
│   ├── xilinx-kv260-starterkit-v2023.2-10140544.bsp  # BSP for Kria KV260
│   ├── zynq_software_kernel_module        # Linux kernel module (DMA driver)
│   └── zynq_software_user_level           # User-level application code
└── transfer_files
    ├── fast_corner_detector.bit.bin       # Bitstream for FPGA fabric
    ├── fast_corner_detector.dtbo          # Device tree overlay for the hardware design
```
Folders **fpga_modules**, **display_software**, **zynq_software_kernel_module** and **zynq_software_user_level** are provided in this repository.

Use this structure as a reference for organizing your workspace to simplify navigation and compatibility with build scripts and deployment tools. 

---

## Full Setup Instructions

This project is divided into modular sections, each with its own dedicated documentation file for clarity and maintainability.

For complete, step-by-step guidance, see the following:

- [Hardware Application](./docs/root/vivado_setup.md) — How to build the hardware design in Vivado
- [Petalinux Setup](./docs/root/petalinux_setup.md) — Petalinux project creation and configuration
- [Board Setup](./docs/root/os_setup.md) — Board environment configuration 
- [Program Execution](./docs/root/program_exec.md) — Running and visualizing the system in real-time

Each guide focuses on a specific part of the deployment pipeline, making it easier to debug, reuse, and adapt for other platforms or applications.


