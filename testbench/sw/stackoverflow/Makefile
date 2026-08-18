# configuration
PYTHON = python3
BAZEL = bazelisk  # or bazel
PROTO_SYNTAX ?= proto3

# generator scripts
SCRIPT_GEN_PROTO = generate_benchmark_proto.py
SCRIPT_GEN_INC   = generate_benchmark_inc.py
SCRIPT_CONVERT   = convert_benchmark.py

# generated files
PROTO_FILE    = benchmark.proto
RAW_INC_FILE  = benchmark.inc
OMP_INC_FILE  = benchmark_omp.inc

# run options
THREADS ?= 32
SIZE ?= 1

.PHONY: all gen build run clean help

# default target
all: gen build run

# Runs every python generator, in order, every time.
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

build:
	@echo "=================================================="
	@echo "[Build] Building with Bazel..."
	$(BAZEL) build :benchmark_main

run:
	@echo "=================================================="
	@echo "[Run] Running Benchmark"
	@echo " Threads: $(THREADS)"
	@echo " Size:    $(SIZE)"
	@echo "=================================================="
	OMP_PROC_BIND=false OMP_NUM_THREADS=$(THREADS) ./bazel-bin/benchmark_main $(SIZE)

clean:
	@echo "[Clean] Removing generated files..."
	rm -f $(PROTO_FILE) $(RAW_INC_FILE) $(OMP_INC_FILE)
	@echo "[Clean] Cleaning Bazel..."
	$(BAZEL) clean
	rm -rf results/* MODULE.bazel.lock

help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "  make gen [PROTO_SYNTAX=proto3] : Force re-run of all Python generation scripts"
	@echo "  make build                     : Compile the C++ binary"
	@echo "  make run                       : Run the binary"
	@echo "  make all                       : gen + build"