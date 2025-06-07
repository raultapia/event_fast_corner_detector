
# Board Environment Setup Guide

---

## Introduction

This guide explains how to prepare the runtime environment on the Kria KV260 board to execute the GPP–FPGA Event-Based FAST Corner Detector application. This includes resizing the SD card partition, installing required packages, and transferring application files to the board.

---

## 1. Initial Access to the Board

1. **Insert the SD card** containing the Petalinux-generated system into the Kria KV260 board.
2. **Power on** the board.
3. **Log in locally** using the serial console or a monitor and keyboard, or remotely via SSH.

To connect via SSH from your host machine:

```bash
ssh petalinux@<KV260_IP>
```
Replace <KV260_IP> with the actual IP address assigned to your Kria board. 

---

## 2. Resize SD Card Partition

By default, the second partition of the SD card might not occupy the entire storage space. You can expand it to utilize all available space on the SD card.

Check available space:

```bash
xilinx-k26-kv:~$ sudo fdisk -l /dev/mmcblk1
```

Resize partition:

```bash
xilinx-k26-kv:~$ sudo parted /dev/mmcblk1
(parted) print
(parted) resizepart 2 100%
(parted) quit
```

Resize filesystem:

```bash
xilinx-k26-kv:~$  sudo resize2fs /dev/mmcblk1p2
```

---

## 3. Install Required Packages

The runtime environment on the Kria board needs several development and runtime packages to support OpenCL, OpenCV, DMA handling, and utility tools.

Run the following commands:

```bash
xilinx-k26-kv:~$ sudo dnf update
xilinx-k26-kv:~$  sudo dnf upgrade
xilinx-k26-kv:~$  sudo dnf repoquery
xilinx-k26-kv:~$  sudo dnf install packagegroup-petalinux-self-hosted
xilinx-k26-kv:~$  sudo dnf install '*opencv*'
xilinx-k26-kv:~$  sudo dnf update make
```
These packages provide headers, tools, OpenCV libraries, and dependencies for compiling and running the user-level application.

---

## 4. Create Application Directories

On the Kria board, create the directory structure that will hold the application binaries, kernel modules, and hardware overlay files:

```bash
xilinx-k26-kv:~$ mkdir -p apps/event_cam_corner_detector
xilinx-k26-kv:~$ cd apps/event_cam_corner_detector
xilinx-k26-kv:~$ mkdir -p hardware_app
```
---

## 5. Transfer Files to Kria

Transfer the previously generated kernel module, user application, and hardware overlay files from your host machine to the appropriate directories on the board.


```bash
<project_folder_path>/software$ scp zynq_software_kernel_module zynq_software_user_level petalinux@<KV260_IP>:/home/petalinux/apps/event_cam_corner_detector
<project_folder_path>/transfers_files$ scp fast_corner_detector.dtbo fast_corner_detector.bit.bin shell.json petalinux@<KV260_IP>:/home/petalinux/apps/event_cam_corner_detector/hardware_app/
```
Ensure that you run these commands from the respective <software/> and <transfer_files/> directories in your project workspace.

---

## Conclusion

At this point, the Kria KV260 board is fully prepared to run the Event-Based FAST Corner Detector application. The following steps have been completed:

Continue with the [program execution](./docs/root/program_exec.md) to complete the deployment process.


