# =========================================================
# 1. Settings
# =========================================================
PROTO_VER ?= --proto3
#PROTO_VER ?= --proto2

NPROCS := 1
OS := $(shell uname -s)
ifeq ($(OS),Linux)
  NPROCS := $(shell nproc)
endif

MAKEFLAGS += -j$(NPROCS)
PYTHON := python3

# Files
PROTO_FILE      := benchmark.proto
INC_FILE        := benchmark.inc

# Scripts
SCRIPT_WRAPPER  := gen_wrapper.py
SCRIPT_DATA     := gen_prepare_data.py
SCRIPT_SETTERS  := gen_set_data.py
SCRIPT_SCENARIO := gen_inc_to_raw.py

# Output Headers
GEN_HEADERS := benchmark_data.h fpga_wrappers.h scenario_loader.h

# =========================================================
# 2. Rules
# =========================================================

.PHONY: all clean

all: $(GEN_HEADERS)
	@echo "============================================================"
	@echo " [Success] All headers generated successfully!"
	@echo " Check files: $(GEN_HEADERS)"
	@echo "============================================================"

# ---------------------------------------------------------
# Rule 1: benchmark_data.h (Raw Data Structs)
# ---------------------------------------------------------
benchmark_data.h: $(PROTO_FILE) $(SCRIPT_DATA)
	@echo "--- Generating $@"
	$(PYTHON) $(SCRIPT_DATA) $(PROTO_FILE) > $@

# ---------------------------------------------------------
# Rule 2: fpga_wrappers.h (Classes + Setters combined)
# ---------------------------------------------------------
# Depends on both wrapper script and setter script
fpga_wrappers.h: $(PROTO_FILE) $(SCRIPT_WRAPPER) $(SCRIPT_SETTERS)
	@echo "--- Generating $@"
	
	# [Step 1] Generate Wrapper Classes
	$(PYTHON) $(SCRIPT_WRAPPER) $(PROTO_FILE) $(PROTO_VER) > $@
	
	# [Step 2] Append Divider Comments
	@echo "" >> $@
	@echo "// --------------------------------------------------------" >> $@
	@echo "// Auto-generated Setters (Appended)" >> $@
	@echo "// --------------------------------------------------------" >> $@
	
	# [Step 3] Append Setters
	$(PYTHON) $(SCRIPT_SETTERS) $(PROTO_FILE) $(PROTO_VER) >> $@

# ---------------------------------------------------------
# Rule 3: scenario_loader.h (Scenario Parsing)
# ---------------------------------------------------------
scenario_loader.h: $(INC_FILE) $(SCRIPT_SCENARIO)
	@echo "--- Generating $@"
	
	# Pass the inc file explicitly. Script writes the output file internally.
	$(PYTHON) $(SCRIPT_SCENARIO) $(INC_FILE)

# ---------------------------------------------------------
# Clean
# ---------------------------------------------------------
clean:
	rm -f $(GEN_HEADERS)
