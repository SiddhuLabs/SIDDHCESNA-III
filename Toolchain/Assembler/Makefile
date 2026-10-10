# Compiler and flags
CXX      := g++
CXXFLAGS := -std=c++17 -g -fdiagnostics-color=always -I.

# Source files and target executable
SRCS     := assembler.cpp Includes/parse.cpp Includes/machine.cpp
TARGET   := assembler

# Default target
all: $(TARGET)

# Build rule
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# Clean built artifacts
clean:
	rm -f $(TARGET)

.PHONY: all clean