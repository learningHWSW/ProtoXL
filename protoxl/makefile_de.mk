# Deserialize and co-resident rules (de_*, co_*, API examples), included after makefile_us_alveo.mk and kept separate so regenerating it does not drop them.

# Per-flavour build dirs, so flavours never share a .xo, xclbin or v++ IP cache (concurrent links on one cache segfault vpl).
DE_TEMP_DIR  := ./_x.de.$(TARGET).$(XSA)
DE_BUILD_DIR := ./build_dir.de.$(TARGET).$(XSA)
CO_TEMP_DIR  := ./_x.coresident.$(TARGET).$(XSA)
CO_BUILD_DIR := ./build_dir.coresident.$(TARGET).$(XSA)

# Kernel flags without the serialize --connectivity options from VPP_FLAGS; connectivity comes from link_config_de.ini / link_config_coresident.ini.
DE_VPP_FLAGS := --save-temps
ifneq ($(TARGET), hw)
DE_VPP_FLAGS += -g
endif

# Clocks: the co-resident build cannot close above ~223 MHz without floorplanning (SLR-crossing host interconnect path); 200 MHz closes with WNS +0.003 ns.
DE_KERNEL_FREQ  ?= 300
CORESIDENT_FREQ ?= 200

# Decode CUs in the co-resident bitstream (link_config_coresident.ini).
CORESIDENT_DE_PES ?= 4

# Performance_Explore for deserialize/co-resident links: Congestion_SpreadLogic_high only added SLR crossings on an uncongested design.
DE_VPP_LDFLAGS :=
ifeq ($(TARGET), hw)
DE_VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Performance_Explore
endif

DE_LINK_CFG := ./link_config_de.ini
CO_LINK_CFG := ./link_config_coresident.ini

DE_EXECUTABLE = ./deserialize_$(Benchmark)

# Separate co-resident decode host built with -DDE_PE_COUNT, since the co-resident xclbin has fewer decode CUs than the host would otherwise open.
CO_DE_EXECUTABLE = ./deserialize_coresident_$(Benchmark)

DE_HOST_SRCS := $(XF_PROJ_ROOT)/common/includes/xcl2/xcl2.cpp ./src/host_de.cpp ./src/benchmark_registry.cpp

# Headers the decode host includes, named so that editing one rebuilds it.
DE_HOST_HDRS := $(wildcard ./include/*.h) $(wildcard ../testbench/hw/$(Benchmark)/*.h)
DE_HWDIR := $(XF_PROJ_ROOT)/testbench/hw/$(Benchmark)

# Schema ROM header compiled into the decode host, one per benchmark (needs protoc and python protobuf).
SCHEMA_ROM_DIR := $(DE_TEMP_DIR)/schema_rom/$(Benchmark)
SCHEMA_ROM := $(SCHEMA_ROM_DIR)/schema_rom.h

# ap_int.h reaches the host through workload.h -> deserialize.h.
HLS_INC ?= $(XILINX_HLS)/include

.PHONY: de_all de_host de_build de_run de_clean \
        ser_api_example deser_api_example co_api_example \
        co_all co_host co_build co_run \
        coresident_host coresident_build coresident_run

$(SCHEMA_ROM): $(DE_HWDIR)/benchmark.proto
	mkdir -p $(SCHEMA_ROM_DIR)
	python3 $(XF_PROJ_ROOT)/testbench/hw/template/gen_schema_rom.py -i $< > $@

de_host: $(DE_EXECUTABLE)

$(DE_EXECUTABLE): $(DE_HOST_SRCS) $(DE_HOST_HDRS) $(SCHEMA_ROM) | check-xrt
	g++ -o $@ $(DE_HOST_SRCS) $(CXXFLAGS) -I$(SCHEMA_ROM_DIR) -I$(HLS_INC) $(LDFLAGS)

$(CO_DE_EXECUTABLE): $(DE_HOST_SRCS) $(DE_HOST_HDRS) $(SCHEMA_ROM) | check-xrt
	g++ -o $@ $(DE_HOST_SRCS) $(CXXFLAGS) -DDE_PE_COUNT=$(CORESIDENT_DE_PES) -I$(SCHEMA_ROM_DIR) -I$(HLS_INC) $(LDFLAGS)

# API examples for include/protoxl_*api.h; gnutella only: make ser_api_example | deser_api_example | co_api_example BENCHMARK=gnutella.
API_EXAMPLE_HDRS := $(DE_HOST_HDRS)
API_EXAMPLE_XCL2 := $(XF_PROJ_ROOT)/common/includes/xcl2/xcl2.cpp
define api_example_suite_check
$(if $(filter gnutella,$(Benchmark)),,$(error $(1) uses gnutella's M1/M2 types: make $(1) BENCHMARK=gnutella))
endef

./ser_api_example: src/ser_api_example.cpp $(API_EXAMPLE_XCL2) $(API_EXAMPLE_HDRS) | check-xrt
	$(call api_example_suite_check,ser_api_example)
	g++ -o $@ $(API_EXAMPLE_XCL2) src/ser_api_example.cpp $(CXXFLAGS) -I$(HLS_INC) $(LDFLAGS)

./deser_api_example: src/deser_api_example.cpp $(API_EXAMPLE_XCL2) $(API_EXAMPLE_HDRS) $(SCHEMA_ROM) | check-xrt
	$(call api_example_suite_check,deser_api_example)
	g++ -o $@ $(API_EXAMPLE_XCL2) src/deser_api_example.cpp $(CXXFLAGS) -I$(SCHEMA_ROM_DIR) -I$(HLS_INC) $(LDFLAGS)

./co_api_example: src/co_api_example.cpp $(API_EXAMPLE_XCL2) $(API_EXAMPLE_HDRS) $(SCHEMA_ROM) | check-xrt
	$(call api_example_suite_check,co_api_example)
	g++ -o $@ $(API_EXAMPLE_XCL2) src/co_api_example.cpp $(CXXFLAGS) -DDE_PE_COUNT=$(CORESIDENT_DE_PES) -DCO_DE_PES=$(CORESIDENT_DE_PES) -I$(SCHEMA_ROM_DIR) -I$(HLS_INC) $(LDFLAGS)

ser_api_example: ./ser_api_example
deser_api_example: ./deser_api_example
co_api_example: ./co_api_example

# ------------------------------------------------------------ deserialize

$(DE_TEMP_DIR)/protoxl_de.xo: src/protoxl_de.cpp include/deserialize.h
	mkdir -p $(DE_TEMP_DIR)
	v++ -c $(DE_VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM) -k protoxl_de --temp_dir $(DE_TEMP_DIR) -I'./include' -o'$@' src/protoxl_de.cpp

$(DE_BUILD_DIR)/protoxl_de.xclbin: $(DE_TEMP_DIR)/protoxl_de.xo
	mkdir -p $(DE_BUILD_DIR)
	v++ -l $(DE_VPP_FLAGS) $(DE_VPP_LDFLAGS) --remote_ip_cache $(DE_TEMP_DIR)/.ipcache --kernel_frequency $(DE_KERNEL_FREQ) --config $(DE_LINK_CFG) -t $(TARGET) --platform $(PLATFORM) --temp_dir $(DE_TEMP_DIR) -o'$@' $(+)

de_build: check-vitis check-device $(DE_BUILD_DIR)/protoxl_de.xclbin

# Emulation needs emconfig.json and XCL_EMULATION_MODE; it uses xrt_emu.ini (device_counter=false) because CU counters crash the simulator on large suites.
ifneq ($(filter $(TARGET),sw_emu hw_emu),)
DE_EMCONFIG := emconfig
DE_EMU_ENV  := XCL_EMULATION_MODE=$(TARGET) XRT_INI_PATH=$(CURDIR)/xrt_emu.ini
else
DE_EMCONFIG :=
DE_EMU_ENV  :=
endif

de_all: check-platform check-device check-vitis $(DE_EXECUTABLE) $(DE_BUILD_DIR)/protoxl_de.xclbin $(DE_EMCONFIG)

DE_BENCHMARKS := bench0 bench1 bench2 bench3 bench4 bench5 gnutella tinystories lobster web legal stackoverflow

ifeq ($(Benchmark),table3)
# Table 3 sweep: every benchmark on hw then hw_emu, with kernel time taken from hw_emu's profile_kernels.csv.
de_run:
	@echo "Deserialize Table 3: every benchmark on HW + HW_EMU"
	@echo ""
	@echo "Phase 1/2: HW (real FPGA)"
	@for b in $(DE_BENCHMARKS); do \
		mkdir -p reports/$$b/de.hw; \
		echo "=== $$b on hw ==="; \
		$(MAKE) de_run TARGET=hw Benchmark=$$b > reports/$$b/de.hw/make.log 2>&1 \
			|| echo "[WARN] $$b failed on hw, see reports/$$b/de.hw/make.log"; \
	done
	@echo ""
	@echo "Phase 2/2: HW_EMU (RTL simulation)"
	@for b in $(DE_BENCHMARKS); do \
		mkdir -p reports/$$b/de.hw_emu; \
		echo "=== $$b on hw_emu ==="; \
		$(MAKE) de_run TARGET=hw_emu Benchmark=$$b > reports/$$b/de.hw_emu/make.log 2>&1 \
			|| echo "[WARN] $$b failed on hw_emu, see reports/$$b/de.hw_emu/make.log"; \
	done
	@echo ""
	@echo "Generating deserialize Table 3 report"
	@python3 utils/generate_de_table3.py --reports-dir reports --output reports/table3/de_table3_report
	@echo ""
	@echo "Done. See reports/table3/de_table3_report.txt/.csv"

else ifeq ($(Benchmark),all)
# Every suite on one target: the decode host is rebuilt per suite (schema compiled in), the xclbin is shared.
de_run:
	@for b in $(DE_BENCHMARKS); do \
		mkdir -p reports/$$b/de.$(TARGET); \
		echo "======================================================"; \
		echo "Deserialize: $$b on $(TARGET)"; \
		echo "======================================================"; \
		$(MAKE) de_run TARGET=$(TARGET) Benchmark=$$b > reports/$$b/de.$(TARGET)/make.log 2>&1 \
			|| echo "[WARN] $$b failed, see reports/$$b/de.$(TARGET)/make.log"; \
		s=reports/$$b/de.$(TARGET)/summary.txt; r=reports/$$b/de.$(TARGET)/run.log; \
		np=$$(grep -c '\[PASS\]' $$r 2>/dev/null || true); nf=$$(grep -c '\[FAIL\]' $$r 2>/dev/null || true); \
		echo "$$b ($(TARGET)): $${np:-0} passed, $${nf:-0} failed" > $$s; \
		grep -E '^(Wire input|Wall time in kernels|Device kernel time|Launches|Concurrency achieved|Throughput|Kernel only)' $$r >> $$s 2>/dev/null \
			|| echo "  (no summary: run failed)" >> $$s; \
		cat $$s; \
	done
	@rm -f reports/de_total_summary_$(TARGET).txt
	@for b in $(DE_BENCHMARKS); do \
		if [ -f reports/$$b/de.$(TARGET)/summary.txt ]; then \
			cat reports/$$b/de.$(TARGET)/summary.txt >> reports/de_total_summary_$(TARGET).txt; \
			echo "" >> reports/de_total_summary_$(TARGET).txt; \
		fi \
	done
	@echo "All deserialize runs completed. See reports/de_total_summary_$(TARGET).txt"

else
# Single run: uses the pre-built or locally built xclbin without rebuilding it; hw_emu timings are simulator wall clock, so read throughput from TARGET=hw.
de_run: check-platform check-device $(DE_EXECUTABLE) $(DE_EMCONFIG)
	@mkdir -p reports/$(Benchmark)/de.$(TARGET)
	@if [ -n "$(DE_EMCONFIG)" ]; then cp -rf $(EMCONFIG_DIR)/emconfig.json .; fi
	@if [ -f "pre-built-bitstream/$(TARGET)/protoxl_de.xclbin" ]; then \
		echo "INFO: Using bitstream from pre-built-bitstream/$(TARGET)/protoxl_de.xclbin"; \
		$(DE_EMU_ENV) $(DE_EXECUTABLE) pre-built-bitstream/$(TARGET)/protoxl_de.xclbin $(Benchmark) \
			| tee reports/$(Benchmark)/de.$(TARGET)/run.log; \
	elif [ -f "$(DE_BUILD_DIR)/protoxl_de.xclbin" ]; then \
		echo "INFO: Using bitstream from $(DE_BUILD_DIR)/protoxl_de.xclbin"; \
		$(DE_EMU_ENV) $(DE_EXECUTABLE) $(DE_BUILD_DIR)/protoxl_de.xclbin $(Benchmark) \
			| tee reports/$(Benchmark)/de.$(TARGET)/run.log; \
	else \
		echo "ERROR: protoxl_de.xclbin not found in pre-built-bitstream/$(TARGET) or $(DE_BUILD_DIR). Run: make de_build TARGET=$(TARGET)"; \
		exit 1; \
	fi
	@if [ "$(TARGET)" = "hw_emu" ]; then \
		LATEST_RUN=$$(ls -td .run/*/hw_emu 2>/dev/null | head -1); \
		if [ -n "$$LATEST_RUN" ]; then \
			PROFILE=$$(find $$LATEST_RUN -name "profile_kernels.csv" 2>/dev/null | head -1); \
			if [ -n "$$PROFILE" ]; then \
				cp "$$PROFILE" reports/$(Benchmark)/de.$(TARGET)/profile_kernels.csv; \
				echo "[INFO] Copied profile_kernels.csv -> reports/$(Benchmark)/de.$(TARGET)/"; \
			fi \
		fi \
	fi
endif

# Co-resident: both kernels in one xclbin; NUM_PES + CORESIDENT_DE_PES must not exceed the 15 HOST[0] masters.

CORESIDENT_XCLBIN := $(CO_BUILD_DIR)/protoxl_coresident.xclbin

$(CO_TEMP_DIR)/protoxl.xo: src/protoxl.cpp
	mkdir -p $(CO_TEMP_DIR)
	v++ -c $(DE_VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM) -k protoxl --temp_dir $(CO_TEMP_DIR) -I'./include' -o'$@' '$<'

$(CO_TEMP_DIR)/protoxl_de.xo: src/protoxl_de.cpp include/deserialize.h
	mkdir -p $(CO_TEMP_DIR)
	v++ -c $(DE_VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM) -k protoxl_de --temp_dir $(CO_TEMP_DIR) -I'./include' -o'$@' src/protoxl_de.cpp

$(CORESIDENT_XCLBIN): $(CO_TEMP_DIR)/protoxl.xo $(CO_TEMP_DIR)/protoxl_de.xo
	mkdir -p $(CO_BUILD_DIR)
	v++ -l $(DE_VPP_FLAGS) $(DE_VPP_LDFLAGS) --remote_ip_cache $(CO_TEMP_DIR)/.ipcache --kernel_frequency $(CORESIDENT_FREQ) --config $(CO_LINK_CFG) -t $(TARGET) --platform $(PLATFORM) --temp_dir $(CO_TEMP_DIR) -o'$@' $(+)

co_build: check-vitis check-device $(CORESIDENT_XCLBIN)
coresident_build: co_build

co_host: $(EXECUTABLE) $(CO_DE_EXECUTABLE)
coresident_host: co_host

co_all: check-platform check-device check-vitis $(EXECUTABLE) $(CO_DE_EXECUTABLE) $(CORESIDENT_XCLBIN) $(DE_EMCONFIG)

# Runs serialize alone, deserialize alone, then both at once (opposite directions of the full-duplex PCIe link).
co_run: co_all
	@mkdir -p reports/$(Benchmark)/coresident.$(TARGET)
	@if [ -n "$(DE_EMCONFIG)" ]; then cp -rf $(EMCONFIG_DIR)/emconfig.json .; fi
	@echo "=== serialize alone ==="
	@$(DE_EMU_ENV) $(EXECUTABLE) $(CORESIDENT_XCLBIN) $(Benchmark) \
		| tee reports/$(Benchmark)/coresident.$(TARGET)/serialize.log
	@echo "=== deserialize alone ==="
	@$(DE_EMU_ENV) $(CO_DE_EXECUTABLE) $(CORESIDENT_XCLBIN) $(Benchmark) \
		| tee reports/$(Benchmark)/coresident.$(TARGET)/deserialize.log
	@echo "=== both concurrently ==="
	@$(DE_EMU_ENV) $(EXECUTABLE) $(CORESIDENT_XCLBIN) $(Benchmark) \
		> reports/$(Benchmark)/coresident.$(TARGET)/both_serialize.log 2>&1 & \
	 $(DE_EMU_ENV) $(CO_DE_EXECUTABLE) $(CORESIDENT_XCLBIN) $(Benchmark) \
		> reports/$(Benchmark)/coresident.$(TARGET)/both_deserialize.log 2>&1 & \
	 wait
	@tail -n 20 reports/$(Benchmark)/coresident.$(TARGET)/both_deserialize.log

coresident_run: co_run

de_clean:
	-rm -rf ./deserialize_* ./ser_api_example ./deser_api_example ./co_api_example ./_x.de.* ./_x.coresident.* ./build_dir.de.* ./build_dir.coresident.*
