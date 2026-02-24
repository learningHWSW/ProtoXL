#
# Copyright 2019-2021 Xilinx, Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
# makefile-generator v1.0.3
#

############################## Help Section ##############################
ifneq ($(findstring Makefile, $(MAKEFILE_LIST)), Makefile)
help:
	$(ECHO) "Makefile Usage:"
	$(ECHO) "  make all TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
	$(ECHO) "      Command to generate the design for specified Target and Shell."
	$(ECHO) ""
	$(ECHO) "  make run TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
	$(ECHO) "      Command to run application in emulation."
	$(ECHO) ""
	$(ECHO) "  make build TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
	$(ECHO) "      Command to build xclbin application."
	$(ECHO) ""
	$(ECHO) "  make host"
	$(ECHO) "      Command to build host application."
	$(ECHO) ""
	$(ECHO) "  make clean "
	$(ECHO) "      Command to remove the generated non-hardware files."
	$(ECHO) ""
	$(ECHO) "  make cleanall"
	$(ECHO) "      Command to remove all the generated files."
	$(ECHO) ""

endif

############################## Setting up Project Variables ##############################
TARGET := hw
VPP_LDFLAGS :=
include ./utils.mk

TEMP_DIR := ./_x.$(TARGET).$(XSA)
BUILD_DIR := ./build_dir.$(TARGET).$(XSA)

LINK_OUTPUT := $(BUILD_DIR)/serialize_multipe.link.xclbin
PACKAGE_OUT = ./package.$(TARGET)

#Hyperprotobench
Benchmark ?= bench0

VPP_PFLAGS := 
CMD_ARGS = $(BUILD_DIR)/serialize_multipe.xclbin $(Benchmark)
#include ./config.mk

CXXFLAGS += -I$(XILINX_XRT)/include -I$(XILINX_VIVADO)/include -Wall -O3 -std=c++1y
#CXXFLAGS += -g
LDFLAGS += -L$(XILINX_XRT)/lib -pthread -lOpenCL

########################## Checking if PLATFORM in allowlist #######################
PLATFORM_BLOCKLIST += nodma 
############################## Setting up Host Variables ##############################
#Custom
CXXFLAGS += -I./src/FPGA_wrapper/$(Benchmark)
CXXFLAGS += -DENABLE_$(Benchmark)
CXXFLAGS += -fopenmp

#Include Required Host Source Files
CXXFLAGS += -I$(XF_PROJ_ROOT)/common/includes/xcl2
HOST_SRCS += $(XF_PROJ_ROOT)/common/includes/xcl2/xcl2.cpp ./src/host.cpp ./src/benchmark_registry.cpp

CXXFLAGS +=-I/opt/Xilinx/Vitis_HLS/2023.2/include/


# Host compiler global settings
CXXFLAGS += -fmessage-length=0
LDFLAGS += -lrt -lstdc++ 

#test
#VPP_LDFLAGS += --kernel_frequency 200
#VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Performance_Explore
#VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Congestion_SpreadLogic_high
############################## Setting up Kernel Variables ##############################
# Kernel compiler global settings
VPP_FLAGS += --save-temps 

EXECUTABLE = ./serialize_$(Benchmark)
EMCONFIG_DIR = $(TEMP_DIR)

##DDR maaping
VPP_LDFLAGS += --connectivity.nk serialize_multipe:1:serialize_multipe_1

# HBM[0] (PE 0, PE 1)
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in0:HBM[0]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out0:HBM[0]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read0:HBM[1]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write0:HBM[1]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in1:HBM[2]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out1:HBM[2]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read1:HBM[3]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write1:HBM[3]

# HBM[1] (PE 2, PE 3)
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in2:HBM[4]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out2:HBM[4]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read2:HBM[5]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write2:HBM[5]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in3:HBM[6]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out3:HBM[6]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read3:HBM[7]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write3:HBM[7]

# HBM[2] (PE 4, PE 5)
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in4:HBM[16]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out4:HBM[16]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read4:HBM[17]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write4:HBM[17]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in5:HBM[18]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out5:HBM[18]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read5:HBM[19]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write5:HBM[19]

# HBM[3] (PE 6, PE 7)
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in6:HBM[20]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out6:HBM[20]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read6:HBM[21]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write6:HBM[21]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.in7:HBM[22]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.out7:HBM[22]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_read7:HBM[23]
VPP_FLAGS += --connectivity.sp serialize_multipe_1.ext_write7:HBM[23]

############################## Setting Targets ##############################
.PHONY: all clean cleanall docs emconfig
all: check-platform check-device check-vitis $(EXECUTABLE) $(BUILD_DIR)/serialize_multipe.xclbin emconfig

.PHONY: host
host: $(EXECUTABLE)

.PHONY: build
build: check-vitis check-device $(BUILD_DIR)/serialize_multipe.xclbin

.PHONY: xclbin
xclbin: build

############################## Setting Rules for Binary Containers (Building Kernels) ##############################
$(TEMP_DIR)/serialize_multipe.xo: src/serialize_multipe.cpp
	mkdir -p $(TEMP_DIR)
	v++ -c $(VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM)   -k serialize_multipe --temp_dir $(TEMP_DIR)  -I'$(<D)' -o'$@' '$<'

$(BUILD_DIR)/serialize_multipe.xclbin: $(TEMP_DIR)/serialize_multipe.xo
	mkdir -p $(BUILD_DIR)
	v++ -l $(VPP_FLAGS) $(VPP_LDFLAGS) -t $(TARGET) --platform $(PLATFORM) --temp_dir $(TEMP_DIR) -o'$(LINK_OUTPUT)' $(+)
	v++ -p $(LINK_OUTPUT) $(VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM) --package.out_dir $(PACKAGE_OUT) -o $(BUILD_DIR)/serialize_multipe.xclbin

############################## Setting Rules for Host (Building Host Executable) ##############################

$(EXECUTABLE): $(HOST_SRCS) | check-xrt
		g++ -o $@ $^ $(CXXFLAGS) $(LDFLAGS)

emconfig:$(EMCONFIG_DIR)/emconfig.json
$(EMCONFIG_DIR)/emconfig.json:
	emconfigutil --platform $(PLATFORM) --od $(EMCONFIG_DIR)
 


############################## Setting Essential Checks and Running Rules ##############################
run: all
ifeq ($(TARGET),$(filter $(TARGET),sw_emu hw_emu))
	cp -rf $(EMCONFIG_DIR)/emconfig.json .
	XCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) $(CMD_ARGS)
else
	$(EXECUTABLE) $(CMD_ARGS)
endif

.PHONY: test
test: $(EXECUTABLE)
ifeq ($(TARGET),$(filter $(TARGET),sw_emu hw_emu))
	XCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) $(CMD_ARGS)
else
	$(EXECUTABLE) $(CMD_ARGS)
endif

############################## Cleaning Rules ##############################
# Cleaning stuff
clean:
	-$(RMDIR) $(EXECUTABLE) $(XCLBIN)/{*sw_emu*,*hw_emu*} 
	-$(RMDIR) profile_* TempConfig system_estimate.xtxt *.rpt *.csv 
	-$(RMDIR) src/*.ll *v++* .Xil emconfig.json dltmp* xmltmp* *.log *.jou *.wcfg *.wdb

cleanall: clean
	-$(RMDIR) build_dir*
	-$(RMDIR) package.*
	-$(RMDIR) .run .ipcache *.protoinst serialize_*
	-$(RMDIR) _x* *xclbin.run_summary qemu-memory-_* emulation _vimage pl* start_simulation.sh *.xclbin

