# Makefile for PipeSim Stage Template

# SystemC installation path - adjust as needed
SYSTEMC_HOME = ../bin/libs/systemc-2.3.1

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I$(SYSTEMC_HOME)/include -I./src
LDFLAGS = -L$(SYSTEMC_HOME)/lib-macosarm -lsystemc -lpthread

# Source and target
SRCDIR = src
TARGET = stage_test
SOURCES = $(SRCDIR)/stage_test.cpp

# Default target
all: $(TARGET)

# Build the test executable
$(TARGET): $(SOURCES) $(SRCDIR)/Stage.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

# Clean target
clean:
	rm -f $(TARGET)

# Run test
test: $(TARGET)
	./$(TARGET)

# Help target
help:
	@echo "Available targets:"
	@echo "  all    - Build the stage test"
	@echo "  test   - Build and run the stage test"
	@echo "  clean  - Remove generated files"
	@echo "  help   - Show this help message"

.PHONY: all clean test help
