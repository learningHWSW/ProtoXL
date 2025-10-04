# ------------------------------------------------------------------
# Makefile for auto-running Python code generators
# ------------------------------------------------------------------

PYTHON := python3

# Python scripts
GEN_PROTO      := gen_proto.py
GEN_WRAPPER    := gen_wrapper2.py
GEN_INIT       := gen_init_product.py

# Default target
all: generate

# Run all scripts in order
generate: $(GEN_PROTO) $(GEN_WRAPPER) $(GEN_INIT)
	@echo "Running gen_proto.py..."
	$(PYTHON) $(GEN_PROTO)
	@echo "Running gen_wrapper2.py..."
	$(PYTHON) $(GEN_WRAPPER) product.proto > fpga_wrappers.h
	@echo "Running gen_init_product.py..."
	$(PYTHON) $(GEN_INIT) > init_product.cpp
	@echo "All scripts executed successfully!"
