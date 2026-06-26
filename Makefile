# ─────────────────────────────────────────────────────────────────────────────
# Makefile — SudokuSolver
# ─────────────────────────────────────────────────────────────────────────────
# Usage:
#   make            → build the release binary (./sudoku)
#   make debug      → build with debug symbols and AddressSanitizer
#   make clean      → remove all build artifacts
#   make run        → build + run
# ─────────────────────────────────────────────────────────────────────────────

# ── Compiler & standard ──────────────────────────────────────────────────────
CXX      := g++
STD      := -std=c++17

# ── Directories ──────────────────────────────────────────────────────────────
SRC_DIR  := src
BIN_DIR  := bin

# ── Sources & target ─────────────────────────────────────────────────────────
SOURCES  := $(wildcard $(SRC_DIR)/*.cpp)
TARGET   := $(BIN_DIR)/sudoku

# ── Flags ────────────────────────────────────────────────────────────────────
WARNINGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion
OPTFLAGS := -O2
DBGFLAGS := -O0 -g3 -fsanitize=address,undefined

CXXFLAGS_RELEASE := $(STD) $(WARNINGS) $(OPTFLAGS)
CXXFLAGS_DEBUG   := $(STD) $(WARNINGS) $(DBGFLAGS)

# ─────────────────────────────────────────────────────────────────────────────
# Default target
# ─────────────────────────────────────────────────────────────────────────────
.PHONY: all debug clean run

all: $(TARGET)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

$(TARGET): $(SOURCES) | $(BIN_DIR)
	@echo "  [CXX] Compiling SudokuSolver (release)..."
	$(CXX) $(CXXFLAGS_RELEASE) $(SOURCES) -o $@
	@echo "  [OK]  Binary → $(TARGET)"

# ─────────────────────────────────────────────────────────────────────────────
# Debug build
# ─────────────────────────────────────────────────────────────────────────────
debug: $(SOURCES) | $(BIN_DIR)
	@echo "  [CXX] Compiling SudokuSolver (debug + ASAN)..."
	$(CXX) $(CXXFLAGS_DEBUG) $(SOURCES) -o $(BIN_DIR)/sudoku_debug
	@echo "  [OK]  Debug binary → $(BIN_DIR)/sudoku_debug"

# ─────────────────────────────────────────────────────────────────────────────
# Run
# ─────────────────────────────────────────────────────────────────────────────
run: all
	@echo ""
	./$(TARGET)

# ─────────────────────────────────────────────────────────────────────────────
# Clean
# ─────────────────────────────────────────────────────────────────────────────
clean:
	@echo "  [RM] Cleaning build artifacts..."
	@rm -rf $(BIN_DIR)
	@echo "  [OK] Done."
