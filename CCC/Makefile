# Makefile for Optimal Game Strategy Project
# This Makefile helps compile and run the project easily

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Target executables
MAIN_TARGET = optimal_game_strategy
ANALYSIS_TARGET = analysis_and_utilities

# Source files
MAIN_SRC = optimal_game_strategy.cpp
ANALYSIS_SRC = analysis_and_utilities.cpp

# Object files
MAIN_OBJ = $(MAIN_SRC:.cpp=.o)
ANALYSIS_OBJ = $(ANALYSIS_SRC:.cpp=.o)

# Phony targets
.PHONY: all clean help run run-analysis run-all build

# Default target
all: $(MAIN_TARGET) $(ANALYSIS_TARGET)

# Main executable
$(MAIN_TARGET): $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "✓ Built $(MAIN_TARGET)"

# Analysis executable
$(ANALYSIS_TARGET): $(ANALYSIS_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "✓ Built $(ANALYSIS_TARGET)"

# Compile .cpp to .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run main program
run: $(MAIN_TARGET)
	@echo "Running $(MAIN_TARGET)..."
	./$(MAIN_TARGET)

# Run analysis program
run-analysis: $(ANALYSIS_TARGET)
	@echo "Running $(ANALYSIS_TARGET)..."
	./$(ANALYSIS_TARGET)

# Run both programs
run-all: run run-analysis

# Build only
build: all
	@echo "✓ Build completed successfully"

# Clean build artifacts
clean:
	rm -f $(MAIN_OBJ) $(ANALYSIS_OBJ) $(MAIN_TARGET) $(ANALYSIS_TARGET)
	@echo "✓ Cleaned up build artifacts"

# Help
help:
	@echo "Available targets:"
	@echo "  make all           - Build all executables"
	@echo "  make build         - Same as 'make all'"
	@echo "  make run           - Build and run main program"
	@echo "  make run-analysis  - Build and run analysis program"
	@echo "  make run-all       - Build and run all programs"
	@echo "  make clean         - Remove build artifacts"
	@echo "  make help          - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make              # Build everything"
	@echo "  make run          # Run the main game strategy solver"
	@echo "  make clean        # Clean up temporary files"

.PHONY: all clean help run run-analysis run-all build
