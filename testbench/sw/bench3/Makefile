# Makefile for Gnutella Benchmark with Bazel
PYTHON = python3

# Files to generate
PROTO_FILE = benchmark.proto
INC_FILE = benchmark.inc

# OpenMP Thread Count
THREADS ?= 10

SIZE ?= 1

.PHONY: all gen build run clean

# Default target: Generate code and Build binary
all: clean gen build run  

# 1. Generate Source Files (Run Python Scripts)
gen: $(PROTO_FILE) benchmark.inc convert_benchmark_inc.py
	@echo "[GEN] Generating C++ Benchmark code (OpenMP enabled)..."
	$(PYTHON) convert_benchmark_inc.py

# 2. Build with Bazel
build: 
	@echo "[BUILD] Building with Bazel..."
	bazelisk build :benchmark_main

# 3. Run Benchmark
run:
	@echo "[RUN] Running Benchmark with $(THREADS) threads and SIZE=$(SIZE)..."
	OMP_NUM_THREADS=$(THREADS) ./bazel-bin/benchmark_main $(SIZE)

# Clean generated files and Bazel cache
clean:
	@echo "[CLEAN] Cleaning up..."
	rm -f *_omp* 
	rm -rf results/*
	rm -f MODULE.bazel.lock
	bazelisk clean

# Help command
help:
	@echo "Available commands:"
	@echo "  make        : Generate code and build binary"
	@echo "  make gen    : Only run Python generators"
	@echo "  make build  : Build the binary using Bazel"
	@echo "  make run    : Run default (THREADS=32, SIZE=1000)"
	@echo "  make run THREADS=1 : Run with specific settings"
	@echo "  make clean  : Remove generated files and clean Bazel cache"
