# Bazel build for the software benchmark.
PYTHON = python3

# generated files
PROTO_FILE = benchmark.proto
INC_FILE = benchmark.inc

# OpenMP threads
THREADS ?= 10

SIZE ?= 1

.PHONY: all gen build run clean

# default: generate, build, run
all: gen build run  

# 1. run the python generators
gen: $(PROTO_FILE) benchmark.inc convert_benchmark_inc.py
	@echo "[GEN] Generating C++ Benchmark code (OpenMP enabled)..."
	$(PYTHON) convert_benchmark_inc.py

# 2. build
build: 
	@echo "[BUILD] Building with Bazel..."
	bazelisk build :benchmark_main

# 3. run
run:
	@echo "[RUN] Running Benchmark with $(THREADS) threads and SIZE=$(SIZE)..."
	OMP_NUM_THREADS=$(THREADS) ./bazel-bin/benchmark_main $(SIZE)

# remove generated files and the Bazel cache
clean:
	@echo "[CLEAN] Cleaning up..."
	rm -f *_omp* 
	rm -rf results/*
	rm -f MODULE.bazel.lock
	bazelisk clean

# help
help:
	@echo "Available commands:"
	@echo "  make        : Generate code and build binary"
	@echo "  make gen    : Only run Python generators"
	@echo "  make build  : Build the binary using Bazel"
	@echo "  make run    : Run default (THREADS=32, SIZE=1000)"
	@echo "  make run THREADS=1 : Run with specific settings"
	@echo "  make clean  : Remove generated files and clean Bazel cache"
