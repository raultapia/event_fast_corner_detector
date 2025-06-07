# Hardware Application Guide for FAST Corner Detector on Kria KV260

---

## Introduction

This guide walks through replicating a **GPP–FPGA implementation of the Event FAST Corner Detector**, using a neuromorphic camera and the **Kria KV260 development board** (Zynq UltraScale+ MPSoC).

The implementation was originally developed using:

- **Vivado and Petalinux v2022.2**
- **Ubuntu 18.04.6**

**Note:** This project is compatible with other versions of Vivado, Petalinux, and Linux distributions.

---

## Hardware Application

### Vivado Project Setup

1. Create a new Vivado project under `<project_folder_path>/hardware` path, and name it `ev_cam_corner_detector_fast`.
2. Select the following options to automatically configure interfaces:
   - **Kria KV260 Vision AI Starter Kit SOM**
   - **Vision AI Starter Kit carrier card**

![Select Device](./docs/root/figures/vivado_setup_fig/select_device.png)

---

### Custom IP Blocks

Create the following custom IP blocks under `<project_folder_path>/hardware/ip_repo` path. VHDL source files are located in the `<project_folder_path>/hardware/fpga_modules` directory.

- `event_fast_corner_detector`
- `axi_dma_wrapper`

---

#### axi_dma_wrapper

- **Location:** `<project_folder_path>/hardware/fpga_modules/axi_dma_wrapper`
- Includes an instance of **AXI Direct Memory Access (DMA)**
- Wraps the Xilinx DMA for use with a custom kernel driver

**DMA Configuration:**

![DMA Config](./docs/root/figures/vivado_setup_fig/dma_config.png)

---

#### event_fast_corner_detector

- **Location:** `<project_folder_path>/hardware/fpga_modules/event_fast_corner_detector`
- Detects and transmits packets of **256 corners**
- Interfaces with AXI DMA for efficient data transfer

![FAST Corner Config](./docs/root/figures/vivado_setup_fig/fast_corner_detector_config.png)

---

## Final Block Design and Build

![Vivado block design](./docs/root/figures/vivado_setup_fig/vivado_block_design.png)

After implementation, generate the required output files:

- `.bin` – bitstream file
- `.xsa` – hardware handoff file

**Important:** These files are necessary for software integration (e.g., Petalinux build process).

---

## Hardware Overlay Application Files

Generate the shell JSON:

```bash
<project_folder_path>$ cd transfer_files
<project_folder_path>/transfer_files$ echo '{ "shell_type" : "XRT_FLAT", "num_slots": "1" }' > shell.json
```

Open XSCT to create the device tree:

```bash
<project_folder_path>$ cd hardware
<project_folder_path>/hardware$ xsct
<xsct_console>$ hsi::open_hw_design event_cam_corner_detector/block_design_wrapper.xsa
<xsct_console>$ createdts -hw event_cam_corner_detector/block_design_wrapper.xsa -zocl -platform-name kria_kv260 -git-branch xlnx_rel_v2022.2 -overlay -compile -out ./dtg_kv260_v0
<xsct_console>$ exit
```

Compile the device tree blob:

```bash
<project_folder_path>/hardware$ dtc -@ -O dtb -o ./dtg_kv260_v0/dtg_kv260_v0/kria_kv260/psu_cortexa53_0/device_tree_domain/bsp/pl.dtbo ./dtg_kv260_v0/dtg_kv260_v0/kria_kv260/psu_cortexa53_0/device_tree_domain/bsp/pl.dtsi
```

Copy and rename the output files:

```bash
<project_folder_path>$ cd transfer_files
<project_folder_path>/transfer_files$ cp ../hardware/dtg_kv260_v0/dtg_kv260_v0/kria_kv260/psu_cortexa53_0/device_tree_domain/bsp/pl.dtbo ./fast_corner_detector.dtbo
<project_folder_path>/transfer_files$ cp ../hardware/.../block_design_wrapper.bin ./fast_corner_detector.bit.bin
```

---

## Conclusion

After completing the steps in this guide, the following hardware application artifacts will have been generated:

- `fast_corner_detector.bit.bin` — the FPGA bitstream used to program the programmable logic (PL) of the Kria KV260
- `fast_corner_detector.dtbo` — the compiled device tree overlay enabling dynamic FPGA configuration at runtime
- `shell.json` — a minimal shell definition required for application loading via the `xmutil` tool

Continue with the [Petalinux setup](./docs/root/petalinux_setup.md).
