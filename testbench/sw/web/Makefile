# --- Configuration ---
PYTHON = python3
BAZEL = bazelisk  # or bazel
PROTO_SYNTAX ?= proto3

# --- File Definitions ---
# Script Files
SCRIPT_GEN_PROTO = generate_benchmark_proto.py
SCRIPT_GEN_INC   = generate_benchmark_inc.py
SCRIPT_CONVERT   = convert_benchmark.py

# Generated Output Files
PROTO_FILE    = benchmark.proto
RAW_INC_FILE  = benchmark.inc
OMP_INC_FILE  = benchmark_omp.inc

# Execution Options
THREADS ?= 32
SIZE ?= 1

.PHONY: all gen build run clean help

# Default Target
all: gen build run

# ---------------------------------------------------------
# [Gen] Generate Files (Sequential & Forced)
# Description: Runs all python scripts in the correct order every time.
# ---------------------------------------------------------
gen:
	@echo "=================================================="
	@echo "[Step 1] Generating Protocol Buffer definition ($(PROTO_SYNTAX))..."
	@echo " -> Running $(SCRIPT_GEN_PROTO) --syntax $(PROTO_SYNTAX)"
	@$(PYTHON) $(SCRIPT_GEN_PROTO) --syntax $(PROTO_SYNTAX)
	@echo ""
	@echo "[Step 2] Generating raw benchmark include..."
	@echo " -> Running $(SCRIPT_GEN_INC)"
	@$(PYTHON) $(SCRIPT_GEN_INC)
	@echo ""
	@echo "[Step 3] Converting to OpenMP version..."
	@echo " -> Running $(SCRIPT_CONVERT)"
	@$(PYTHON) $(SCRIPT_CONVERT)
	@echo "=================================================="
	@echo ">> Generation Complete."

# ---------------------------------------------------------
# [Build] Build Only (Bazel)
# ---------------------------------------------------------
build:
	@echo "=================================================="
	@echo "[Build] Building with Bazel..."
	$(BAZEL) build :benchmark_main

# ---------------------------------------------------------
# [Run] Execute Only
# ---------------------------------------------------------
run:
	@echo "=================================================="
	@echo "[Run] Running Benchmark"
	@echo " Threads: $(THREADS)"
	@echo " Size:    $(SIZE)"
	@echo "=================================================="
	OMP_PROC_BIND=false OMP_NUM_THREADS=$(THREADS) ./bazel-bin/benchmark_main $(SIZE)

# ---------------------------------------------------------
# [Clean] Cleanup
# ---------------------------------------------------------
clean:
	@echo "[Clean] Removing generated files..."
	rm -f $(PROTO_FILE) $(RAW_INC_FILE) $(OMP_INC_FILE)
	@echo "[Clean] Cleaning Bazel..."
	$(BAZEL) clean
	rm -rf results/* MODULE.bazel.lock

# ---------------------------------------------------------
# [Help] Usage Information
# ---------------------------------------------------------
help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "  make gen [PROTO_SYNTAX=proto3] : Force re-run of all Python generation scripts"
	@echo "  make build                     : Compile the C++ binary"
	@echo "  make run                       : Run the binary"
	@echo "  make all                       : gen + build"