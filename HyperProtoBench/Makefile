SUBDIRS := bench0 bench1 bench2 bench3 bench4 bench5

.PHONY: all clean $(SUBDIRS)

all: $(SUBDIRS)

$(SUBDIRS):
	@echo "=== Running benchmark inside $@ ==="
	cd $@ && bazelisk run :benchmark_main

clean:
	@for dir in $(SUBDIRS); do \
		echo "=== Cleaning $$dir ==="; \
		find $$dir -maxdepth 1 -type f \
			! -name "benchmark.cc" \
			! -name "benchmark.inc" \
			! -name "benchmark.proto" \
			! -name "BUILD" \
			! -name "Makefile" \
			! -name "MODULE.bazel" \
			-delete; \
		find $$dir -maxdepth 1 -type l -name "bazel-*" -delete; \
	done
	@echo "Clean complete."
