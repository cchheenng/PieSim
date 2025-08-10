
# Makefile for Stage Test
# SystemC simulation makefile

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

# SystemC settings
SYSTEMC_HOME ?= ../../bin/libs/systemc-2.3.1
SYSTEMC_INCDIR = $(SYSTEMC_HOME)/include
SYSTEMC_LIBDIR = $(SYSTEMC_HOME)/lib-macosarm

# Include and library paths
INCDIR = -I. -I$(SYSTEMC_INCDIR)
LIBDIR = -L$(SYSTEMC_LIBDIR)
LIBS = -lsystemc -lm

# Target executable
TARGET = stage_test

# Source files
SRCS = stage_test.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Header dependencies
HEADERS = Stage.h

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LIBDIR) $(LIBS)

# Compile source files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCDIR) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)

# Run the test
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Print variables for debugging
print-vars:
	@echo "CXX: $(CXX)"
	@echo "CXXFLAGS: $(CXXFLAGS)"
	@echo "SYSTEMC_HOME: $(SYSTEMC_HOME)"
	@echo "INCDIR: $(INCDIR)"
	@echo "LIBDIR: $(LIBDIR)"
	@echo "LIBS: $(LIBS)"

.PHONY: all clean run debug print-vars
