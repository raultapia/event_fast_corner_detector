#!/bin/bash

echo "Generating root markdown docs..."
doxygen docs/root/Doxyfile

echo "Generating display software docs..."
doxygen docs/display_software/Doxyfile

echo "Generating kernel module docs..."
doxygen docs/zynq_software_kernel_module/Doxyfile

echo "Generating user-level software docs..."
doxygen docs/zynq_software_user_level/Doxyfile

echo "Generating FPGA module docs..."
doxygen docs/fpga_modules/Doxyfile

echo "Docs generated. Open docs/index.html to browse."
