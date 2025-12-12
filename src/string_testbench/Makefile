# ------------------------------------------------------------------
# Makefile for auto-running Python code generators
# ------------------------------------------------------------------

PYTHON := python3

# Python Scripts
GEN_PROTO    := gen_proto.py
GEN_WRAPPER  := gen_wrapper.py
GEN_PREPARE  := gen_prepare_data.py
GEN_SETTER   := gen_set_data.py

# Generated Files
PROTO_FILE   := product.proto
WRAPPER_H    := fpga_wrappers.h
DATA_H       := benchmark_data.h
RUNNER_H     := benchmark_runner.h

# Default target
all: generate

generate:
	@echo "--- [1] Generating Proto File ---"
	$(PYTHON) $(GEN_PROTO)

	@echo "--- [2] Generating FPGA Wrapper Header ---"
	$(PYTHON) $(GEN_WRAPPER) $(PROTO_FILE) > $(WRAPPER_H)

	@echo "--- [3] Generating Static Data Header (Prepare Data) ---"
	$(PYTHON) $(GEN_PREPARE)

	@echo "--- [4] Generating Setter Logic Header (Set Data) ---"
	$(PYTHON) $(GEN_SETTER)

	@echo "Done! You can now compile host.cpp with these headers."

clean:
	rm -f $(PROTO_FILE) $(WRAPPER_H) $(DATA_H) $(RUNNER_H)







