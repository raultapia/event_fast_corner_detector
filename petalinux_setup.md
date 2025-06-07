# Petalinux Setup Guide

---

## Introduction

This guide provides detailed steps to set up a Petalinux project for the GPP-FPGA Event-Based FAST Corner Detector system on the Kria KV260 board.

---

## 1. Petalinux Install and Upgrade

Install PetaLinux from the official site, and ensure your PetaLinux version is up to date before creating your project. This guide is developed for version 2022.2 running on Ubuntu 18.04, but it works for other versions of both the OS and PetaLinux as well.

```bash
<project_folder_path>$ petalinux-upgrade -u http://petalinux.xilinx.com/sswreleases/rel-v2022/sdkupdate/2022.2_update1/ -p "aarch64" --wget-args "--wait 1 -nH --cut-dirs=4"
```

You can check for updates at the specified URL. If an update is available, apply it before continuing.

---

## 2. Creating the Petalinux Project

Use the official BSP for the Kria KV260 provided by Xilinx:

```bash
<project_folder_path>$ cd software
<project_folder_path>/software$ petalinux-create -t project -s xilinx-kv260-starterkit-v2022.2-10141622.bsp --name plnxEvCam
```

---

## 5. Building the Project

Build the Petalinux image:

```bash
<project_folder_path>/software$ cd plnxEvCam
<project_folder_path>/software/plnxEvCam$ petalinux-build
```

---


## 3. Enable FPGA Manager

To enable dynamic FPGA application loading, the following configuration option must be enabled:

```bash
<project_folder_path>/software/plnxEvCam$ petalinux-config 
```

In the configuration menu that appears, navigate to the appropriate kernel settings and ensure that FPGA Manager support is enabled.

![FPGA Manager Configuration](./docs/root/figures/petalinux_setup_fig/fpga_man_conf.png)

Ensure these options are also configured as follows:

![Image Packaging Configuration](./docs/root/figures/petalinux_setup_fig/files_conf.png)

---

## 4. Root Filesystem Configuration

Enable the following rootfs packages:

```bash
<project_folder_path>$ petalinux-config -c rootfs
```
```
Filesystem Packages -->
  console --> utils --> git --> [*] git
  base --> dnf --> [*] dnf
  x11 --> base --> libdrm --> [*] libdrm
  x11 --> base --> libdrm --> [*] libdrm-tests
  x11 --> base --> libdrm --> [*] libdrm-kms
  libs --> xrt --> [*] xrt
  libs --> xrt --> [*] xrt-dev
  libs --> zocl --> [*] zocl
  libs --> opencl-headers --> [*] opencl-headers
  libs --> opencl-clhpp --> [*] opencl-clhpp-dev

Petalinux Package Groups -->
  packagegroup-petalinux --> [*] packagegroup-petalinux
  packagegroup-petalinux-gstreamer --> [*] packagegroup-petalinux-gstreamer
  packagegroup-petalinux-opencv --> [*] packagegroup-petalinux-opencv
  packagegroup-petalinux-v4lutils --> [*] packagegroup-petalinux-v4lutils
  packagegroup-petalinux-x11 --> [*] packagegroup-petalinux-x11

user packages -->
  [*] kernel-devsrc
```

Also, manually add this line to your rootfs config file:

```bash
CONFIG_kernel-devsrc
```

Path to edit:
```
<project_folder_path>/software/plnxEvCam/project-spec/meta-user/conf/user-rootfsconfig
```

---

## 5. Re-building the Project

Build again the Petalinux image:

```bash
<project_folder_path>/software/plnxEvCam$ petalinux-build
```

Build the SDK to enable application cross-compilation:

```bash
<project_folder_path>/software/plnxEvCam$ petalinux-build --sdk
```

Package boot files:

```bash
<project_folder_path>/software/plnxEvCam$ petalinux-package --boot --u-boot --force
```

Generate the `.wic` image for SD card flashing:

```bash
<project_folder_path>software/plnxEvCam/$ petalinux-package --wic --images-dir images/linux/ --bootfiles "ramdisk.cpio.gz.u-boot,boot.scr,Image,system.dtb,system-zynqmp-sck-kv-g-revB.dtb" --disk-name "mmcblk1"
```

---

## Conclusion

After completing this setup process, a `.wic` image that can be used to flash a complete OS to an SD card is generated.

Continue with the [board environment setup](./docs/root/os_setup.md).
