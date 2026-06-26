/**
 * @file Sudoku.cpp
 * @brief Implementation of the Sudoku class.
 *
 * Contains all method bodies declared in Sudoku.h.
 * Key design decisions:
 *  - Bitmask constraint tracking for O(1) candidate lookup.
 *  - MRV (Minimum Remaining Values) heuristic for cell selection.
 *  - Random board generation via Fisher-Yates shuffle on digit order.
 */

#include "Sudoku.h"

#include <algorithm>
#include <cassert>
#include <climits>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
// Construction
// ─────────────────────────────────────────────────────────────────────────────

Sudoku::Sudoku() {
    // Zero-initialise both boards (std::array is aggregate-initialised)
    for (auto& row : m_board)         row.fill(EMPTY_CELL);
    for (auto& row : m_originalBoard) row.fill(EMPTY_CELL);
}

// ─────────────────────────────────────────────────────────────────────────────
// Public Interface
// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::loadPuzzle() {
    std::cout << "\nEnter the Sudoku puzzle (9 rows × 9 columns).\n"
              << "Use 0 for empty cells. Separate numbers with spaces.\n\n";

    int valuesRead = 0;

    for (int row = 0; row < GRID_SIZE; ++row) {
        std::cout << "  Row " << (row + 1) << ": ";
        for (int col = 0; col < GRID_SIZE; ++col) {
            int value{};
            if (!(std::cin >> value)) {
                throw std::invalid_argument(
                    "Invalid input: expected an integer at row " +
                    std::to_string(row + 1) + ", col " + std::to_string(col + 1));
            }
            if (value < 0 || value > 9) {
                throw std::invalid_argument(
                    "Value out of range [0-9]: " + std::to_string(value) +
                    " at row " + std::to_string(row + 1) +
                    ", col " + std::to_string(col + 1));
            }
            m_board[row][col] = value;
            ++valuesRead;
        }
    }

    if (valuesRead < GRID_SIZE * GRID_SIZE) {
        throw std::invalid_argument(
            "Incomplete puzzle: expected 81 values, got " +
            std::to_string(valuesRead));
    }

    // Snapshot the original so we can display it later
    m_originalBoard = m_board;
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::loadPuzzleFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    int valuesRead = 0;
    int value{};

    for (int row = 0; row < GRID_SIZE && file >> value; ++row) {
        // We already read `value` for (row, 0) in the loop condition
        for (int col = 0; col < GRID_SIZE; ++col) {
            if (col > 0 && !(file >> value)) {
                throw std::invalid_argument(
                    "Incomplete file: expected 81 values.");
            }
            if (value < 0 || value > 9) {
                throw std::invalid_argument(
                    "Value out of range [0-9]: " + std::to_string(value));
            }
            m_board[row][col] = value;
            ++valuesRead;
        }
    }

    if (valuesRead != GRID_SIZE * GRID_SIZE) {
        throw std::invalid_argument(
            "File must contain exactly 81 values, found " +
            std::to_string(valuesRead));
    }

    m_originalBoard = m_board;
    std::cout << "Puzzle loaded from file: " << filename << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::printBoard(const std::string& label) const {
    if (!label.empty()) {
        // Centre the label above a 37-character-wide grid
        const int gridWidth = 37;
        int padding = static_cast<int>((gridWidth - label.size()) / 2);
        std::cout << std::string(std::max(0, padding), ' ') << label << "\n";
    }

    for (int row = 0; row < GRID_SIZE; ++row) {
        // Draw horizontal divider before rows 0, 3, 6
        if (row % BOX_SIZE == 0) {
            printHorizontalDivider();
        }

        for (int col = 0; col < GRID_SIZE; ++col) {
            // Draw vertical divider before columns 0, 3, 6
            if (col % BOX_SIZE == 0) {
                std::cout << "| ";
            }

            int cell = m_board[row][col];
            if (cell == EMPTY_CELL) {
                std::cout << "· ";   // Middle-dot for empty cells
            } else {
                std::cout << cell << " ";
            }
        }
        std::cout << "|\n";
    }
    printHorizontalDivider();
    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::isValid() const {
    // Check every row
    for (int row = 0; row < GRID_SIZE; ++row) {
        if (!isRowValid(row)) {
            std::cerr << "  ✗ Duplicate value detected in row " << (row + 1) << ".\n";
            return false;
        }
    }

    // Check every column
    for (int col = 0; col < GRID_SIZE; ++col) {
        if (!isColValid(col)) {
            std::cerr << "  ✗ Duplicate value detected in column " << (col + 1) << ".\n";
            return false;
        }
    }

    // Check every 3×3 box
    for (int startRow = 0; startRow < GRID_SIZE; startRow += BOX_SIZE) {
        for (int startCol = 0; startCol < GRID_SIZE; startCol += BOX_SIZE) {
            if (!isBoxValid(startRow, startCol)) {
                std::cerr << "  ✗ Duplicate value detected in box at ("
                          << (startRow + 1) << ", " << (startCol + 1) << ").\n";
                return false;
            }
        }
    }

    return true;
}

// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::solve() {
    return backtrack(/*stepByStep=*/false);
}

// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::isSolved() const {
    for (int row = 0; row < GRID_SIZE; ++row) {
        for (int col = 0; col < GRID_SIZE; ++col) {
            if (m_board[row][col] == EMPTY_CELL) return false;
        }
    }
    return isValid();
}

// ─────────────────────────────────────────────────────────────────────────────

int Sudoku::countSolutions(int limit) {
    // Work on a copy so that we don't corrupt m_board for the caller
    Board savedBoard = m_board;
    int count = 0;
    countBacktrack(count, limit);
    m_board = savedBoard; // restore
    return count;
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::generatePuzzle(const std::string& difficulty) {
    // Reset the board
    for (auto& row : m_board) row.fill(EMPTY_CELL);

    // Step 1 – fill a complete random solution
    fillBoard();

    // Step 2 – decide how many clues to retain
    int cluesTarget = 30; // default: medium
    if      (difficulty == "easy")   cluesTarget = 36;
    else if (difficulty == "medium") cluesTarget = 30;
    else if (difficulty == "hard")   cluesTarget = 25;
    else {
        std::cerr << "Unknown difficulty \"" << difficulty
                  << "\". Defaulting to medium.\n";
    }

    // Step 3 – remove clues while keeping a unique solution
    removeClues(cluesTarget);

    m_originalBoard = m_board;
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create file: " + filename);
    }

    for (int row = 0; row < GRID_SIZE; ++row) {
        for (int col = 0; col < GRID_SIZE; ++col) {
            file << m_board[row][col];
            if (col < GRID_SIZE - 1) file << " ";
        }
        file << "\n";
    }

    std::cout << "Board saved to: " << filename << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::solveStepByStep() {
    std::cout << "\n[Step-by-step mode — press Enter after each step]\n\n";
    return backtrack(/*stepByStep=*/true);
}

// ─────────────────────────────────────────────────────────────────────────────

const Board& Sudoku::getBoard() const          { return m_board; }
const Board& Sudoku::getOriginalBoard() const  { return m_originalBoard; }

// ─────────────────────────────────────────────────────────────────────────────
// Private – Bitmask Helpers
// ─────────────────────────────────────────────────────────────────────────────

/**
 * Each "mask" is a 10-bit integer.  Bit i (1 ≤ i ≤ 9) is set when digit i
 * is already present in that row / column / box.  Bit 0 is unused.
 *
 * OR-ing rowMask | colMask | boxMask yields all forbidden digits for a cell.
 * A candidate d is legal iff  (combinedMask >> d) & 1  ==  0.
 */

int Sudoku::rowMask(int row) const {
    int mask = 0;
    for (int col = 0; col < GRID_SIZE; ++col) {
        mask |= (1 << m_board[row][col]);
    }
    return mask;
}

int Sudoku::colMask(int col) const {
    int mask = 0;
    for (int row = 0; row < GRID_SIZE; ++row) {
        mask |= (1 << m_board[row][col]);
    }
    return mask;
}

int Sudoku::boxMask(int row, int col) const {
    int mask = 0;
    int startRow = (row / BOX_SIZE) * BOX_SIZE;
    int startCol = (col / BOX_SIZE) * BOX_SIZE;
    for (int r = startRow; r < startRow + BOX_SIZE; ++r) {
        for (int c = startCol; c < startCol + BOX_SIZE; ++c) {
            mask |= (1 << m_board[r][c]);
        }
    }
    return mask;
}

// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::isSafe(int row, int col, int num) const {
    // num is safe iff it is absent from the row, column, AND box masks
    int forbidden = rowMask(row) | colMask(col) | boxMask(row, col);
    return !((forbidden >> num) & 1);
}

// ─────────────────────────────────────────────────────────────────────────────

std::vector<int> Sudoku::getCandidates(int row, int col) const {
    int forbidden = rowMask(row) | colMask(col) | boxMask(row, col);
    std::vector<int> candidates;
    candidates.reserve(9);
    for (int d = 1; d <= 9; ++d) {
        if (!((forbidden >> d) & 1)) {
            candidates.push_back(d);
        }
    }
    return candidates;
}

// ─────────────────────────────────────────────────────────────────────────────
// Private – MRV Cell Selection
// ─────────────────────────────────────────────────────────────────────────────

/**
 * MRV (Minimum Remaining Values) heuristic:
 * Among all empty cells, pick the one with the fewest legal candidates.
 * This dramatically reduces the branching factor near the top of the
 * recursion tree, yielding a much smaller search space in practice.
 *
 * Tie-breaking: we prefer cells in the top-left corner (natural order),
 * which keeps the recursion depth manageable.
 */
std::optional<Cell> Sudoku::findBestEmptyCell() const {
    int minCandidates = INT_MAX;
    std::optional<Cell> bestCell;

    for (int row = 0; row < GRID_SIZE; ++row) {
        for (int col = 0; col < GRID_SIZE; ++col) {
            if (m_board[row][col] != EMPTY_CELL) continue;

            int count = static_cast<int>(getCandidates(row, col).size());

            // If a cell has 0 candidates, the current branch is a dead end.
            if (count == 0) return Cell{row, col}; // propagate failure fast

            if (count < minCandidates) {
                minCandidates = count;
                bestCell = Cell{row, col};
            }
        }
    }
    return bestCell;
}

// ─────────────────────────────────────────────────────────────────────────────
// Private – Core Backtracking
// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::backtrack(bool stepByStep) {
    // Base case: no empty cell → puzzle is solved
    auto cellOpt = findBestEmptyCell();
    if (!cellOpt.has_value()) return true;

    auto [row, col] = *cellOpt;

    // Try each candidate for this cell
    for (int num : getCandidates(row, col)) {
        m_board[row][col] = num;

        if (stepByStep) {
            std::cout << "  Placing " << num
                      << " at (" << (row + 1) << ", " << (col + 1) << ")\n";
            std::cin.ignore();  // Wait for Enter
        }

        if (backtrack(stepByStep)) return true;

        // Undo placement (backtrack)
        m_board[row][col] = EMPTY_CELL;

        if (stepByStep) {
            std::cout << "  Backtracking from (" << (row + 1)
                      << ", " << (col + 1) << ")\n";
        }
    }

    return false;  // No valid number found → trigger backtrack in caller
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::countBacktrack(int& count, int limit) {
    if (count >= limit) return;

    auto cellOpt = findBestEmptyCell();
    if (!cellOpt.has_value()) {
        ++count;
        return;
    }

    auto [row, col] = *cellOpt;

    for (int num : getCandidates(row, col)) {
        m_board[row][col] = num;
        countBacktrack(count, limit);
        m_board[row][col] = EMPTY_CELL;
        if (count >= limit) return;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Private – Validation Helpers
// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::isRowValid(int row) const {
    std::array<bool, GRID_SIZE + 1> seen{};
    for (int col = 0; col < GRID_SIZE; ++col) {
        int val = m_board[row][col];
        if (val == EMPTY_CELL) continue;
        if (seen[val]) return false;
        seen[val] = true;
    }
    return true;
}

bool Sudoku::isColValid(int col) const {
    std::array<bool, GRID_SIZE + 1> seen{};
    for (int row = 0; row < GRID_SIZE; ++row) {
        int val = m_board[row][col];
        if (val == EMPTY_CELL) continue;
        if (seen[val]) return false;
        seen[val] = true;
    }
    return true;
}

bool Sudoku::isBoxValid(int startRow, int startCol) const {
    std::array<bool, GRID_SIZE + 1> seen{};
    for (int r = startRow; r < startRow + BOX_SIZE; ++r) {
        for (int c = startCol; c < startCol + BOX_SIZE; ++c) {
            int val = m_board[r][c];
            if (val == EMPTY_CELL) continue;
            if (seen[val]) return false;
            seen[val] = true;
        }
    }
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// Private – Display Helpers
// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::printHorizontalDivider() const {
    // Format: +-------+-------+-------+
    std::cout << "+";
    for (int i = 0; i < BOX_SIZE; ++i) {
        std::cout << "-------+";
    }
    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
// Private – Random Generation Helpers
// ─────────────────────────────────────────────────────────────────────────────

bool Sudoku::fillBoard() {
    // Use a thread_local Mersenne Twister so repeated calls stay random
    static std::mt19937 rng(std::random_device{}());

    auto cellOpt = findBestEmptyCell();
    if (!cellOpt.has_value()) return true;  // Board completely filled

    auto [row, col] = *cellOpt;

    // Shuffle digits 1-9 for random ordering
    std::vector<int> digits = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::shuffle(digits.begin(), digits.end(), rng);

    for (int num : digits) {
        if (isSafe(row, col, num)) {
            m_board[row][col] = num;
            if (fillBoard()) return true;
            m_board[row][col] = EMPTY_CELL;
        }
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────────────

void Sudoku::removeClues(int cluesTarget) {
    static std::mt19937 rng(std::random_device{}());

    // Build a shuffled list of all 81 cell positions
    std::vector<std::pair<int,int>> cells;
    cells.reserve(GRID_SIZE * GRID_SIZE);
    for (int r = 0; r < GRID_SIZE; ++r)
        for (int c = 0; c < GRID_SIZE; ++c)
            cells.emplace_back(r, c);
    std::shuffle(cells.begin(), cells.end(), rng);

    int cluesRemaining = GRID_SIZE * GRID_SIZE;  // Start with 81 clues

    for (auto [r, c] : cells) {
        if (cluesRemaining <= cluesTarget) break;

        int backup = m_board[r][c];
        m_board[r][c] = EMPTY_CELL;
        --cluesRemaining;

        // Count solutions on a working copy
        Board savedBoard = m_board;
        int solutions = 0;
        countBacktrack(solutions, 2);   // We only need to know if count > 1
        m_board = savedBoard;

        if (solutions != 1) {
            // Removing this clue breaks uniqueness — restore it
            m_board[r][c] = backup;
            ++cluesRemaining;
        }
    }
}
