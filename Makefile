# Makefile for PipeSim Stage Template

# Allow override from environment
SYSTEMC_HOME ?= ../bin/libs/systemc-2.3.1
SYSTEMC_INCLUDEDIR ?= $(SYSTEMC_HOME)/include
# On macOS/ARM this is typically lib-macosarm; allow override if different
SYSTEMC_LIBDIR ?= $(SYSTEMC_HOME)/lib-macosarm

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra
INCFLAGS := -I$(SYSTEMC_INCLUDEDIR) -I./src
LDFLAGS ?= -L$(SYSTEMC_LIBDIR) -lsystemc -lpthread

SRCDIR := src
TARGET := stage_test
SOURCES := $(SRCDIR)/stage_test.cpp

.PHONY: all clean test run help

all: $(TARGET)

$(TARGET): $(SOURCES) $(SRCDIR)/Stage.h
	$(CXX) $(CXXFLAGS) $(INCFLAGS) $(SOURCES) -o $@ $(LDFLAGS)

test: run

run: $(TARGET)
	DYLD_LIBRARY_PATH=$(SYSTEMC_LIBDIR):$$DYLD_LIBRARY_PATH ./$(TARGET)

clean:
	rm -f $(TARGET)

help:
	@echo "Available targets:"
	@echo "  all    - Build the stage test"
	@echo "  run    - Run the test (sets DYLD_LIBRARY_PATH)"
	@echo "  test   - Alias of run"
	@echo "  clean  - Remove generated files"
	@echo "Variables (override via env or make VAR=...):"
	@echo "  SYSTEMC_HOME ($(SYSTEMC_HOME))"
	@echo "  SYSTEMC_INCLUDEDIR ($(SYSTEMC_INCLUDEDIR))"
	@echo "  SYSTEMC_LIBDIR ($(SYSTEMC_LIBDIR))"
	@echo "  CXX ($(CXX))"
	@echo "  CXXFLAGS ($(CXXFLAGS))"
	@echo "  LDFLAGS ($(LDFLAGS))"


