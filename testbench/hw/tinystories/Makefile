# -----------------------------------------------------------------------------
# ProtoXL Framework Build Script
# Department of Electrical and Computer Engineering, Inha University
# -----------------------------------------------------------------------------

NPROCS := 1
OS := $(shell uname -s)
ifeq ($(OS),Linux)
  NPROCS := $(shell nproc)
endif

MAKEFLAGS += -j$(NPROCS)
PYTHON := python3

# Target Specifications
PROTO_SYNTAX    ?= proto3
PROTO_FILE      := benchmark.proto
INC_FILE        := benchmark.inc

# Generators
SCRIPT_WRAPPER  := gen_wrapper.py
SCRIPT_DATA     := gen_prepare_data.py
SCRIPT_SETTERS  := gen_set_data.py
SCRIPT_SCENARIO := gen_runtime_parser.py

# Artifacts
GEN_HEADERS := benchmark_data.h fpga_wrappers.h runtime_parser.h

.PHONY: all clean info

all: $(GEN_HEADERS)
	@echo "Target headers to generate: $(GEN_HEADERS)"
info:
	@echo "Target headers to generate: $(GEN_HEADERS)"

benchmark_data.h: $(PROTO_FILE) $(SCRIPT_DATA)
	@$(PYTHON) $(SCRIPT_DATA) -i $(PROTO_FILE) > $@

fpga_wrappers.h: $(PROTO_FILE) $(SCRIPT_WRAPPER) $(SCRIPT_SETTERS)
	@$(PYTHON) $(SCRIPT_WRAPPER) -i $(PROTO_FILE) --syntax $(PROTO_SYNTAX) > $@
	@echo "\n// --- Auto-generated Data Setters ---" >> $@
	@$(PYTHON) $(SCRIPT_SETTERS) -i $(PROTO_FILE) >> $@

runtime_parser.h: $(PROTO_FILE) $(SCRIPT_SCENARIO)
	@$(PYTHON) $(SCRIPT_SCENARIO) -i $(PROTO_FILE) > $@

clean:
	rm -f $(GEN_HEADERS)
