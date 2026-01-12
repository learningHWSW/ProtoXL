# ------------------------------------------------------------------
# Makefile for FPGA Benchmark Generation
# ------------------------------------------------------------------

PYTHON := python3

# Python Scripts
GEN_PROTO    := gen_proto.py
GEN_WRAPPER  := gen_wrapper.py
GEN_PREPARE  := gen_prepare_data.py
GEN_SETTER   := gen_set_data.py

# Generated Files
PROTO_FILE   := benchmark.proto
WRAPPER_H    := fpga_wrappers.h
DATA_H       := benchmark_data.h
RUNNER_H     := benchmark_runner.h

# ------------------------------------------------------------------
# Targets
# ------------------------------------------------------------------

.PHONY: all clean generate

# Default Target
all: clean generate

# Main generation target that produces all headers
generate: $(PROTO_FILE) $(WRAPPER_H) $(DATA_H) $(RUNNER_H)
	@echo "All benchmark headers generated successfully."

# 1. Generate Proto File
$(PROTO_FILE): $(GEN_PROTO)
	@echo "--- [1] Generating Proto File ($(PROTO_FILE)) ---"
	$(PYTHON) $(GEN_PROTO) $(PROTO_FILE)

# 2. Generate FPGA Wrappers
$(WRAPPER_H): $(GEN_WRAPPER) $(PROTO_FILE)
	@echo "--- [2] Generating FPGA Wrapper Header ($(WRAPPER_H)) ---"
	$(PYTHON) $(GEN_WRAPPER) $(PROTO_FILE) > $(WRAPPER_H)

# 3. Generate Data Preparation Header
$(DATA_H): $(GEN_PREPARE) $(PROTO_FILE)
	@echo "--- [3] Generating Benchmark Data Header ($(DATA_H)) ---"
	$(PYTHON) $(GEN_PREPARE) $(PROTO_FILE) > $(DATA_H)

# 4. Generate Runner/Setter Header
$(RUNNER_H): $(GEN_SETTER) $(PROTO_FILE)
	@echo "--- [4] Generating Benchmark Runner Header ($(RUNNER_H)) ---"
	$(PYTHON) $(GEN_SETTER) $(PROTO_FILE) > $(RUNNER_H)

# Clean up generated files
clean:
	@echo "--- Cleaning Generated Files ---"
	rm -f $(PROTO_FILE) $(WRAPPER_H) $(DATA_H) $(RUNNER_H)
