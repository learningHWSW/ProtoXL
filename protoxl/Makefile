
MK_PATH := $(abspath $(lastword $(MAKEFILE_LIST)))
COMMON_REPO ?= $(shell bash -c 'export MK_PATH=$(MK_PATH); echo $${MK_PATH%protoxl/*}')
PWD = $(shell readlink -f .)
XF_PROJ_ROOT = $(shell readlink -f $(COMMON_REPO))
SHELL := /bin/bash

########################## Checking if PLATFORM in allowlist #######################
PLATFORM_BLOCKLIST += nodma 
#PLATFORM ?= xilinx_u250_gen3x16_xdma_4_1_202210_1
PLATFORM ?= xilinx_u55c_gen3x16_xdma_3_202210_1
DEV_ARCH := $(shell platforminfo -p $(PLATFORM) | grep 'FPGA Family' | sed 's/.*://' | sed '/ai_engine/d' | sed 's/^[[:space:]]*//')
CPU_TYPE := $(shell platforminfo -p $(PLATFORM) | grep 'CPU Type' | sed 's/.*://' | sed '/ai_engine/d' | sed 's/^[[:space:]]*//')

ifeq ($(CPU_TYPE), cortex-a9)
HOST_ARCH := aarch32
else ifneq (,$(findstring cortex-a, $(CPU_TYPE)))
HOST_ARCH := aarch64
else
HOST_ARCH := x86
endif

ifeq ($(DEV_ARCH), zynquplus)
ifeq ($(HOST_ARCH), aarch64)
include makefile_zynqmp.mk
else
include makefile_us_alveo.mk
endif
else ifeq ($(DEV_ARCH), versal)
ifeq ($(HOST_ARCH), x86)
include makefile_versal_alveo.mk
else
include makefile_versal_ps.mk
endif
else
include makefile_us_alveo.mk
endif

# Deserialize and co-resident (serialize + deserialize) flavours.
include makefile_de.mk

# Flavour targets: ser_* / deser_* / co_* aliases; the original all/host/build/run and de_* names still work.
.PHONY: ser_all ser_host ser_build ser_run ser_clean \
        deser_all deser_host deser_build deser_run deser_clean co_clean

ser_all: all
ser_host: host
ser_build: build
ser_run: run
ser_clean: clean

deser_all: de_all
deser_host: de_host
deser_build: de_build
deser_run: de_run
deser_clean: de_clean
co_clean: de_clean

############################## Help Section ##############################
help:
	$(ECHO) "Makefile Usage:  make <target> TARGET=<sw_emu|hw_emu|hw> BENCHMARK=<suite>"
	$(ECHO) "  TARGET    sw_emu | hw_emu | hw (default hw)"
	$(ECHO) "  BENCHMARK bench0..bench5 gnutella tinystories lobster web legal stackoverflow (default bench0)"
	$(ECHO) "            run targets also accept BENCHMARK=all (every suite) and BENCHMARK=table3 (hw + hw_emu report)"
	$(ECHO) ""
	$(ECHO) "SERIALIZE (protoxl.cpp, host.cpp, link_config.ini)"
	$(ECHO) "  make ser_host  BENCHMARK=<suite>             build ./serialize_<suite>"
	$(ECHO) "  make ser_build TARGET=<t>                    build the serialize xclbin"
	$(ECHO) "  make ser_all   TARGET=<t>                    check platform/device/Vitis, then build ./serialize_<suite>"
	$(ECHO) "  make ser_run   TARGET=<t> BENCHMARK=<suite>  run serialize -> reports/<suite>/<t>/run.log"
	$(ECHO) "  make ser_api_example BENCHMARK=gnutella      build ./ser_api_example (Encoder / BatchEncoder,"
	$(ECHO) "                                               include/protoxl_ser_api.h)"
	$(ECHO) "  make ser_clean                               remove generated non-hardware files"
	$(ECHO) "      (aliases of all / host / build / run / clean)"
	$(ECHO) ""
	$(ECHO) "DESERIALIZE (protoxl_de.cpp, host_de.cpp, link_config_de.ini)"
	$(ECHO) "  make deser_host  BENCHMARK=<suite>             build ./deserialize_<suite>"
	$(ECHO) "  make deser_build TARGET=<t>                    build the deserialize xclbin"
	$(ECHO) "  make deser_all   TARGET=<t>                    host + xclbin (+ emconfig for emulation)"
	$(ECHO) "  make deser_run   TARGET=<t> BENCHMARK=<suite>  run deserialize -> reports/<suite>/de.<t>/run.log"
	$(ECHO) "                                                 (uses pre-built-bitstream/<t>/protoxl_de.xclbin if present)"
	$(ECHO) "  make deser_api_example BENCHMARK=gnutella      build ./deser_api_example (Decoder / BatchDecoder,"
	$(ECHO) "                                                 include/protoxl_deser_api.h)"
	$(ECHO) "  make deser_clean                               remove deserialize and co-resident build outputs"
	$(ECHO) "      (aliases of de_host / de_build / de_all / de_run / de_clean)"
	$(ECHO) "      Inputs: testbench/sw/<suite>/results/, from testbench/ref/populate_goldens.py"
	$(ECHO) ""
	$(ECHO) "CO-RESIDENT (both kernels in one xclbin, link_config_coresident.ini)"
	$(ECHO) "  make co_host  BENCHMARK=<suite>             build both hosts"
	$(ECHO) "  make co_build TARGET=<t>                    build the two-kernel xclbin"
	$(ECHO) "  make co_all   TARGET=<t>                    both hosts + xclbin (+ emconfig)"
	$(ECHO) "  make co_run   TARGET=<t> BENCHMARK=<suite>  serialize alone, deserialize alone, then both"
	$(ECHO) "                                              -> reports/<suite>/coresident.<t>/"
	$(ECHO) "  make co_api_example BENCHMARK=gnutella      build ./co_api_example (encode -> decode round trip,"
	$(ECHO) "                                              include/protoxl_api.h)"
	$(ECHO) "  make co_clean                               same as deser_clean"
	$(ECHO) ""
	$(ECHO) "OTHER"
	$(ECHO) "  make cleanall                               remove all generated files"
	$(ECHO) "  python3 utils/generate_hw.py --config hw_config.json   regenerate serialize config files"
	$(ECHO) ""
