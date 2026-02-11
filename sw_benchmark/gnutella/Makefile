# --- Configuration ---
PYTHON = python3
BAZEL = bazelisk  # or bazel

# --- File Definitions ---
# Script Files
SCRIPT_GEN_PROTO = generate_benchmark_proto.py
SCRIPT_GEN_INC   = generate_benchmark_inc.py
SCRIPT_CONVERT   = convert_benchmark.py

# Generated Output Files
PROTO_FILE   = benchmark.proto
RAW_INC_FILE = benchmark.inc        # Output of Step 2
OMP_INC_FILE = benchmark_omp.inc    # Output of Step 3 (Included in C++)

# Execution Options (Defaults)
THREADS ?= 32
SIZE ?= 1

.PHONY: all gen build run clean help

# Default Target: Generate and Build
all: gen build

# ---------------------------------------------------------
# [Step 1] Generate Proto
# Description: Generates the .proto file using the python script.
# ---------------------------------------------------------
$(PROTO_FILE): $(SCRIPT_GEN_PROTO)
	@echo "=================================================="
	@echo "[Step 1] Generating Protocol Buffer definition..."
	$(PYTHON) $(SCRIPT_GEN_PROTO)

# ---------------------------------------------------------
# [Step 2] Generate Benchmark Inc
# Description: Generates the basic benchmark.inc file.
# ---------------------------------------------------------
$(RAW_INC_FILE): $(SCRIPT_GEN_INC)
	@echo "=================================================="
	@echo "[Step 2] Generating raw benchmark include..."
	$(PYTHON) $(SCRIPT_GEN_INC)

# ---------------------------------------------------------
# [Step 3] Convert Benchmark
# Description: Converts benchmark.inc to benchmark_omp.inc using OpenMP.
#              This target depends on benchmark.inc (Step 2).
# ---------------------------------------------------------
$(OMP_INC_FILE): $(RAW_INC_FILE) $(SCRIPT_CONVERT)
	@echo "=================================================="
	@echo "[Step 3] Converting to OpenMP version..."
	$(PYTHON) $(SCRIPT_CONVERT)

# ---------------------------------------------------------
# [Master Gen]
# Description: Generates all necessary files (Proto, Omp Inc) before building.
# ---------------------------------------------------------
gen: $(PROTO_FILE) $(OMP_INC_FILE)

# ---------------------------------------------------------
# [Build] Bazel Build
# Description: Builds the project using Bazel after generation is complete.
# ---------------------------------------------------------
build: gen
	@echo "=================================================="
	@echo "[Build] Building with Bazel..."
	$(BAZEL) build  //:benchmark_main

# ---------------------------------------------------------
# [Run] Benchmark Execution
# Description: Runs the benchmark with specified threads and working set size.
# Usage: make run THREADS=16 SIZE=1000
# ---------------------------------------------------------
run: build
	@echo "=================================================="
	@echo "[Run] Running Benchmark..."
	@echo " -> Threads: $(THREADS)"
	@echo " -> Size:    $(SIZE)"
	@echo "=================================================="
	OMP_PROC_BIND=true OMP_NUM_THREADS=$(THREADS) $(BAZEL) run  //:benchmark_main -- $(SIZE) 

# ---------------------------------------------------------
# [Clean]
# Description: Removes generated files and cleans Bazel artifacts.
# ---------------------------------------------------------
clean:
	rm -f $(PROTO_FILE) $(RAW_INC_FILE) $(OMP_INC_FILE)
	rm -f *.bin
	$(BAZEL) clean

# ---------------------------------------------------------
# [Help]
# Description: Displays available commands.
# ---------------------------------------------------------
help:
	@echo "Usage: make [target] [variables]"
	@echo ""
	@echo "Targets:"
	@echo "  all      : Generate code and build binary (Default)"
	@echo "  gen      : Generate all required source files (Proto, Inc, OMP)"
	@echo "  build    : Build the project using Bazel"
	@echo "  run      : Run the benchmark (Builds if necessary)"
	@echo "  clean    : Remove generated files and clean Bazel cache"
	@echo "  help     : Show this help message"
