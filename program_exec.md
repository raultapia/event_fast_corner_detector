
# Application Execution Guide

---

At this stage, the operating system on the Kria KV260 is fully configured, and all necessary components have been transferred to the board. You can now proceed to run the full FAST Corner Detector application.

---

## 1. Load the Kernel Module

Navigate to the kernel module directory and build the driver:

```bash
xilinx-k26-kv:~$ cd ~/apps/event_cam_corner_detector/zynq_software_kernel_module/
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_kernel_module/$ make
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_kernel_module/$ sudo insmod dma-driver-signal.ko
```
---

## 2 Load FPGA Overlay

Copy the FPGA bitstream and overlay files to the firmware directory:

```bash
xilinx-k26-kv:~$ sudo mkdir /lib/firmware/xilinx/fast_corner_detector
xilinx-k26-kv:~$ cd ~/apps/event_cam_corner_detector/hardware_app
xilinx-k26-kv:~/apps/event_cam_corner_detector/hardware_app$ cp fast_corner_detector.dtbo fast_corner_detector.bit.bin shell.json /lib/firmware/xilinx/fast_corner_detector
xilinx-k26-kv:~/apps/event_cam_corner_detector/hardware_app$ sudo xmutil unloadapp
xilinx-k26-kv:~/apps/event_cam_corner_detector/hardware_app$ sudo xmutil loadapp fast_corner_detector
```

---

## 3 Build and Run User-Level App

Navigate to the user-level application directory and compile it:

```bash
xilinx-k26-kv:~$ cd ~/apps/event_cam_corner_detector/zynq_software_user_level/
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_user_level/$ mkdir build && cd build
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_user_level/$ cmake ..
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_user_level/$ make
xilinx-k26-kv:~/apps/event_cam_corner_detector/zynq_software_user_level/$ sudo ./corner_detector <camera|emulator>
```
Replace <camera|emulator> with:

- **camera** to use a live connected event-based camera
- **emulator** to use a data emulator instead

By running `dmesg -w` you should be able to see messages related to DMA operations and interrups generations.
---

## 4 Visualize Output

Build and the visualization client in your host machine:

```bash
<project_folder_path>$ cd /software/display_software
<project_folder_path>/software/display_software$ mkdir build && cd build
<project_folder_path>/software/display_software/build$ cmake ..
<project_folder_path>/software/display_software/build$ make
<project_folder_path>/software/display_software/build$ ./fast_corner_detector_client <server_ip> <corners_per_image> <camera|emulator>
```

Where:

- **server_ip** is the IP address of the device running the corner detector

- **corners_per_image** is the number of corners to display per image 

- **camera|emulator** matches the mode used by the detector

Ensure that both devices are on the same network and can communicate.

---

## Conclusion

With all steps completed, the event-based corner detection system should now be running, processing events in real-time and optionally displaying results through the visualization tool.