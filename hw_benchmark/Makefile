# =========================================================
# 1. Settings
# =========================================================
PYTHON := python3

# Files
PROTO_FILE     := benchmark.proto
INC_FILE       := benchmark.inc

# Scripts
SCRIPT_WRAPPER := gen_wrapper.py
SCRIPT_DATA    := gen_prepare_data.py
SCRIPT_SETTERS := gen_set_data.py
SCRIPT_SCENARIO:= gen_inc_to_raw.py

# Output Headers
# fpga_wrappers.h will contain both classes and setters
GEN_HEADERS := benchmark_data.h fpga_wrappers.h scenario_loader.h

# =========================================================
# 2. Rules
# =========================================================

.PHONY: all clean

all: clean $(GEN_HEADERS)
	@echo "============================================================"
	@echo " [Success] All headers generated successfully!"
	@echo " Check files: $(GEN_HEADERS)"
	@echo "============================================================"

# ---------------------------------------------------------
# Rule 1: benchmark_data.h (Raw Data Structs)
# ---------------------------------------------------------
benchmark_data.h: $(PROTO_FILE) $(SCRIPT_DATA)
	@echo "--- Generating benchmark_data.h ---"
	$(PYTHON) $(SCRIPT_DATA) > benchmark_data.h

# ---------------------------------------------------------
# Rule 2: fpga_wrappers.h (Classes + Setters combined)
# ---------------------------------------------------------
fpga_wrappers.h: $(PROTO_FILE) $(SCRIPT_WRAPPER) $(SCRIPT_SETTERS)
	@echo "--- Generating fpga_wrappers.h ---"
	
	# [Step 1] Generate Wrapper Classes (Overwrite file)
	# IMPORTANT: Must pass $(PROTO_FILE) as argument!
	$(PYTHON) $(SCRIPT_WRAPPER) $(PROTO_FILE) > fpga_wrappers.h
	
	@echo "" >> fpga_wrappers.h
	@echo "// --------------------------------------------------------" >> fpga_wrappers.h
	@echo "// Auto-generated Setters (Appended)" >> fpga_wrappers.h
	@echo "// --------------------------------------------------------" >> fpga_wrappers.h
	
	# [Step 2] Generate Setters and Append (>>)
	# We use grep to remove '#pragma once' and self-include to avoid errors
	$(PYTHON) $(SCRIPT_SETTERS) $(PROTO_FILE) | grep -v "#pragma once" | grep -v '#include "fpga_wrappers.h"' >> fpga_wrappers.h

# ---------------------------------------------------------
# Rule 3: scenario_loader.h (Scenario Parsing)
# ---------------------------------------------------------
scenario_loader.h: $(INC_FILE) $(SCRIPT_SCENARIO)
	@echo "--- Generating scenario_loader.h ---"
	
	# IMPORTANT: Do NOT use '>' redirection here.
	# The script writes the file internally.
	$(PYTHON) $(SCRIPT_SCENARIO)

# ---------------------------------------------------------
# Clean
# ---------------------------------------------------------
clean:
	rm -f $(GEN_HEADERS)
