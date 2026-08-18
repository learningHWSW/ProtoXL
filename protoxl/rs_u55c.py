"""Runs RapidStream DSE on the generated .xo for the U55C."""

__copyright__ = """
Copyright (c) 2024 RapidStream Design Automation, Inc. and contributors.  All rights reserved.
The contributor(s) of this file has/have agreed to the RapidStream Contributor License Agreement.
"""

from rapidstream import get_u55c_vitis_device_factory, RapidStreamVitis
import os
import shutil
import glob

CURR_DIR = os.path.dirname(os.path.abspath(__file__))
RS_DIR = os.path.join(CURR_DIR, "rapidstream")

# Create the project.
rs = RapidStreamVitis(f"{RS_DIR}/{os.path.basename(__file__)}")

# Target device.
u55c_factory = get_u55c_vitis_device_factory("xilinx_u55c_gen3x16_xdma_3_202210_1")
rs.set_virtual_device(u55c_factory.generate_virtual_device())

# Design object file.
rs.add_xo_file(f"{CURR_DIR}/_x.hw.xilinx_u55c_gen3x16_xdma_3_202210_1/protoxl.xo")

# Platform and connectivity.
rs.set_vitis_platform("xilinx_u55c_gen3x16_xdma_3_202210_1")
rs.set_vitis_connectivity_config(f"{CURR_DIR}/link_config.ini")

# Clock target.
rs.add_clock("ap_clk", period_ns=3.333)

# Control ports.
rs.assign_port_to_region("ap_clk", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region("ap_rst_n", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region("interrupt", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region(".*s_axi_control_.*", "SLOT_X0Y0:SLOT_X0Y0")

# Run DSE.
rs.run_dse(max_workers=2)

# Copy the first generated .xclbin up into rapidstream/.
print("DSE complete. Searching for generated .xclbin files...")
xclbin_files = glob.glob(os.path.join(RS_DIR, "**", "*.xclbin"), recursive=True)

if xclbin_files:
    print(f"Found {len(xclbin_files)} .xclbin file(s):")
    for f in xclbin_files:
        print(f"  - {f}")
        
    first_xclbin = xclbin_files[0]
    destination_path = os.path.join(RS_DIR, os.path.basename(first_xclbin))
    
    shutil.copy2(first_xclbin, destination_path)
    print(f"\n Copied {first_xclbin} to {destination_path}")
else:
    print("Warning: No .xclbin files were generated during this run.")
