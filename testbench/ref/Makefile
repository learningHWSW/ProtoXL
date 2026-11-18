# Reference deserializer -- host-only, no Vitis or protobuf C++ needed.

CXX      ?= g++
CXXFLAGS ?= -O2 -g -std=c++17 -Wall -Wextra

BIN  := deserialize_ref
SRCS := ref_main.cc deserialize_ref.cc
OBJS := $(SRCS:.cc=.o)

.PHONY: all clean test

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cc deserialize_ref.h pdir.h ref_schema.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# make test regenerates the corpus and checks every message against an independent protobuf parse (CORPUS defaults to a scratch dir).
CORPUS ?= /tmp/protoxl_corpus
test: $(BIN)
	python3 run_ref_check.py --corpus $(CORPUS)

clean:
	rm -f $(BIN) $(OBJS)
