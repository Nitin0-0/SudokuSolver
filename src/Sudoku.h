/**
 * @file Sudoku.h
 * @brief Header file for the Sudoku class.
 *
 * Declares the Sudoku class with all public and private members.
 * The class encapsulates a 9x9 Sudoku board and provides methods
 * to load, validate, solve, and display puzzles.
 *
 * Algorithm: Backtracking with constraint propagation
 * Time Complexity:  O(9^m) where m = number of empty cells (worst case)
 * Space Complexity: O(m) for the recursion stack (depth = number of empty cells)
 */

#pragma once

#include <array>
#include <climits>
#include <optional>
#include <string>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
// Constants
// ─────────────────────────────────────────────────────────────────────────────

static constexpr int GRID_SIZE  = 9;   ///< Total rows/columns in the board
static constexpr int BOX_SIZE   = 3;   ///< Side length of a 3×3 sub-box
static constexpr int EMPTY_CELL = 0;   ///< Sentinel value representing an empty cell

// ─────────────────────────────────────────────────────────────────────────────
// Type Aliases
// ─────────────────────────────────────────────────────────────────────────────

/// A 9×9 grid stored as a 2-D std::array for compile-time bounds and efficiency.
using Board = std::array<std::array<int, GRID_SIZE>, GRID_SIZE>;

/// Represents a (row, col) coordinate on the board.
struct Cell {
    int row;
    int col;
};

// ─────────────────────────────────────────────────────────────────────────────
// Sudoku Class
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @class Sudoku
 * @brief Encapsulates a 9×9 Sudoku puzzle with solving capabilities.
 *
 * Responsibilities:
 *  - Load a puzzle from console input or a file.
 *  - Validate the initial board for rule violations.
 *  - Solve the puzzle using recursive backtracking.
 *  - Count total number of solutions.
 *  - Generate a random puzzle at a requested difficulty level.
 *  - Print the board in a human-readable grid format.
 *  - Save the solved board to a file.
 */
class Sudoku {
public:
    // ── Construction ────────────────────────────────────────────────────────
    Sudoku();  ///< Default-constructs an empty (all-zero) board.

    // ── Public Interface ────────────────────────────────────────────────────

    /**
     * @brief Reads 81 integers from stdin into the board.
     *
     * Values must be in [0, 9] where 0 represents an empty cell.
     * Throws std::invalid_argument on bad input.
     */
    void loadPuzzle();

    /**
     * @brief Loads a puzzle from a plain-text file.
     *
     * The file must contain exactly 81 space- or newline-separated integers
     * in [0, 9].
     *
     * @param filename Path to the input file.
     * @throws std::runtime_error if the file cannot be opened.
     * @throws std::invalid_argument on malformed input.
     */
    void loadPuzzleFromFile(const std::string& filename);

    /**
     * @brief Prints the current board state to stdout in a formatted grid.
     *
     * Draws box-dividers every 3 rows/columns for readability.
     * Dots (·) are used in place of zeros for visual clarity.
     *
     * @param label Optional heading printed above the grid.
     */
    void printBoard(const std::string& label = "") const;

    /**
     * @brief Validates the current board against all Sudoku rules.
     *
     * Checks every row, column, and 3×3 box for duplicate non-zero values.
     *
     * @return true  if the board contains no rule violations.
     * @return false otherwise.
     */
    bool isValid() const;

    /**
     * @brief Attempts to solve the puzzle in-place using backtracking.
     *
     * @return true  if a solution was found (board is updated).
     * @return false if no solution exists (board is unchanged).
     */
    bool solve();

    /**
     * @brief Checks whether every cell is filled with a valid digit.
     *
     * @return true if the board is completely and correctly filled.
     */
    bool isSolved() const;

    /**
     * @brief Counts the total number of distinct solutions.
     *
     * Uses the same backtracking engine but continues after the first
     * solution is found.  Useful for detecting uniquely-solvable puzzles.
     *
     * @param limit Stop counting after this many solutions (default: unlimited).
     * @return Number of solutions found (up to limit).
     */
    int countSolutions(int limit = INT_MAX);

    /**
     * @brief Generates a random valid Sudoku puzzle.
     *
     * Fills a complete board randomly, then removes clues according to
     * the requested difficulty level, guaranteeing a unique solution.
     *
     * @param difficulty "easy" (~35 clues), "medium" (~30), "hard" (~25).
     */
    void generatePuzzle(const std::string& difficulty = "medium");

    /**
     * @brief Saves the current board to a text file.
     *
     * @param filename Path to the output file.
     * @throws std::runtime_error if the file cannot be created.
     */
    void saveToFile(const std::string& filename) const;

    /**
     * @brief Solves the puzzle step-by-step, printing each placement.
     *
     * Useful for visualising the backtracking process.
     *
     * @return true if a solution was found.
     */
    bool solveStepByStep();

    /**
     * @brief Returns a read-only reference to the internal board.
     */
    const Board& getBoard() const;

    /**
     * @brief Returns a read-only reference to the initial (unsolved) board.
     */
    const Board& getOriginalBoard() const;

private:
    // ── Data Members ─────────────────────────────────────────────────────────
    Board m_board;          ///< Current (possibly partially solved) board state.
    Board m_originalBoard;  ///< Snapshot of the board as loaded (for reset/display).

    // ── Core Solving Helpers ─────────────────────────────────────────────────

    /**
     * @brief Finds the next empty cell using the Minimum Remaining Values (MRV)
     *        heuristic — i.e., the empty cell with the fewest legal candidates.
     *
     * Choosing the most-constrained cell first prunes the search tree
     * significantly compared to simple top-left-to-bottom-right scanning.
     *
     * @return std::optional<Cell> with the chosen cell, or std::nullopt if none.
     */
    std::optional<Cell> findBestEmptyCell() const;

    /**
     * @brief Checks whether placing `num` at (row, col) violates any constraint.
     *
     * @param row  Row index [0, 8].
     * @param col  Column index [0, 8].
     * @param num  Digit to test [1, 9].
     * @return true if placing `num` here is legal.
     */
    bool isSafe(int row, int col, int num) const;

    /**
     * @brief Returns the set of digits already used in the given row.
     *
     * @param row Row index [0, 8].
     * @return Bitmask where bit i (1-indexed) is set if digit i is present.
     */
    int rowMask(int row) const;

    /**
     * @brief Returns the set of digits already used in the given column.
     */
    int colMask(int col) const;

    /**
     * @brief Returns the set of digits already used in the 3×3 box
     *        that contains cell (row, col).
     */
    int boxMask(int row, int col) const;

    /**
     * @brief Returns a list of legal candidates for cell (row, col).
     */
    std::vector<int> getCandidates(int row, int col) const;

    /**
     * @brief Core recursive backtracking function.
     *
     * @param stepByStep If true, prints each placement/backtrack to stdout.
     * @return true if the puzzle is solved from the current board state.
     */
    bool backtrack(bool stepByStep = false);

    /**
     * @brief Recursive solver that counts solutions instead of stopping at one.
     *
     * @param[in,out] count Running total of solutions found so far.
     * @param limit         Stop after this many solutions.
     */
    void countBacktrack(int& count, int limit);

    // ── Validation Helpers ───────────────────────────────────────────────────

    /// Returns true if all values in the given row are valid (no duplicate non-zeros).
    bool isRowValid(int row) const;

    /// Returns true if all values in the given column are valid.
    bool isColValid(int col) const;

    /// Returns true if all values in the 3×3 box whose top-left corner is
    /// (startRow, startCol) are valid.
    bool isBoxValid(int startRow, int startCol) const;

    // ── Display Helpers ───────────────────────────────────────────────────────

    /// Prints a horizontal divider (used between every third row).
    void printHorizontalDivider() const;

    // ── Generation Helpers ────────────────────────────────────────────────────

    /**
     * @brief Fills the board with a complete, randomly-ordered valid solution.
     *
     * Seeds std::mt19937 with a random_device for true randomness.
     *
     * @return true (always succeeds for an empty starting board).
     */
    bool fillBoard();

    /**
     * @brief Removes clues from a complete board while ensuring a unique solution.
     *
     * @param cluesTarget Number of filled cells to retain.
     */
    void removeClues(int cluesTarget);
};
