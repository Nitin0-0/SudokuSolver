/**
 * @file main.cpp
 * @brief Entry point for the Sudoku Solver application.
 *
 * Presents an interactive menu that lets the user:
 *   1. Enter and solve a puzzle manually.
 *   2. Load and solve a puzzle from a file.
 *   3. Generate a random puzzle at a chosen difficulty.
 *   4. Solve step-by-step.
 *   5. Count the number of solutions for any puzzle.
 *   6. Exit.
 *
 * All error conditions (bad input, unsolvable puzzle) are caught and
 * reported without crashing the application.
 */

#include "Sudoku.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

// ─────────────────────────────────────────────────────────────────────────────
// Utility helpers
// ─────────────────────────────────────────────────────────────────────────────

/// Clears any residual characters from std::cin.
static void flushCin() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/// Prints a banner separating sections visually.
static void printBanner(const std::string& title) {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║  " << title
              << std::string(36 - title.size(), ' ') << "║\n";
    std::cout << "╚══════════════════════════════════════╝\n";
}

// ─────────────────────────────────────────────────────────────────────────────
// Menu actions
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Reads a puzzle from the console, validates, and solves it.
 */
static void runConsoleInput() {
    printBanner("Manual Puzzle Entry");

    Sudoku sudoku;

    try {
        sudoku.loadPuzzle();
    } catch (const std::exception& e) {
        std::cerr << "\n[Error] " << e.what() << "\n";
        return;
    }

    sudoku.printBoard("Original Puzzle");

    std::cout << "Validating puzzle...\n";
    if (!sudoku.isValid()) {
        std::cerr << "\n[Error] The puzzle is invalid (see details above).\n";
        return;
    }
    std::cout << "  ✔ Puzzle is valid.\n\n";

    std::cout << "Solving...\n\n";
    if (sudoku.solve()) {
        sudoku.printBoard("Solved Puzzle");

        // Offer to save
        std::cout << "Save solved puzzle to a file? (y/n): ";
        char ch{};
        std::cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            try {
                sudoku.saveToFile(filename);
            } catch (const std::exception& e) {
                std::cerr << "[Error] " << e.what() << "\n";
            }
        }
    } else {
        std::cout << "No solution exists for the given puzzle.\n";
    }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Loads a puzzle from a user-specified file, validates, and solves it.
 */
static void runFileInput() {
    printBanner("Load Puzzle From File");

    std::string filename;
    std::cout << "Enter the path to the puzzle file: ";
    flushCin();
    std::getline(std::cin, filename);

    Sudoku sudoku;
    try {
        sudoku.loadPuzzleFromFile(filename);
    } catch (const std::exception& e) {
        std::cerr << "\n[Error] " << e.what() << "\n";
        return;
    }

    sudoku.printBoard("Loaded Puzzle");

    std::cout << "Validating puzzle...\n";
    if (!sudoku.isValid()) {
        std::cerr << "\n[Error] The puzzle is invalid.\n";
        return;
    }
    std::cout << "  ✔ Puzzle is valid.\n\n";

    std::cout << "Solving...\n\n";
    if (sudoku.solve()) {
        sudoku.printBoard("Solved Puzzle");

        std::cout << "Save solved puzzle? (y/n): ";
        char ch{};
        std::cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            std::string outFile;
            std::cout << "Enter filename: ";
            std::cin >> outFile;
            try {
                sudoku.saveToFile(outFile);
            } catch (const std::exception& e) {
                std::cerr << "[Error] " << e.what() << "\n";
            }
        }
    } else {
        std::cout << "No solution exists for the given puzzle.\n";
    }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Generates a random Sudoku at the user's chosen difficulty and
 *        optionally solves it.
 */
static void runGenerate() {
    printBanner("Random Puzzle Generator");

    std::cout << "Choose difficulty:\n"
              << "  1. Easy   (~36 clues)\n"
              << "  2. Medium (~30 clues)\n"
              << "  3. Hard   (~25 clues)\n"
              << "  > ";

    int choice{};
    std::cin >> choice;

    std::string difficulty;
    switch (choice) {
        case 1: difficulty = "easy";   break;
        case 2: difficulty = "medium"; break;
        case 3: difficulty = "hard";   break;
        default:
            std::cerr << "Invalid choice. Defaulting to medium.\n";
            difficulty = "medium";
    }

    std::cout << "\nGenerating a " << difficulty << " puzzle...\n\n";

    Sudoku sudoku;
    sudoku.generatePuzzle(difficulty);
    sudoku.printBoard("Generated Puzzle (" + difficulty + ")");

    std::cout << "Solve this puzzle? (y/n): ";
    char ch{};
    std::cin >> ch;
    if (ch == 'y' || ch == 'Y') {
        if (sudoku.solve()) {
            sudoku.printBoard("Solved Puzzle");
        } else {
            // Should never happen for generated puzzles
            std::cout << "No solution exists.\n";
        }
    }

    std::cout << "Save puzzle to file? (y/n): ";
    std::cin >> ch;
    if (ch == 'y' || ch == 'Y') {
        std::string filename;
        std::cout << "Enter filename: ";
        std::cin >> filename;
        try {
            sudoku.saveToFile(filename);
        } catch (const std::exception& e) {
            std::cerr << "[Error] " << e.what() << "\n";
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Reads a puzzle and solves it step-by-step, showing each placement.
 */
static void runStepByStep() {
    printBanner("Step-by-Step Solver");

    Sudoku sudoku;
    try {
        sudoku.loadPuzzle();
    } catch (const std::exception& e) {
        std::cerr << "\n[Error] " << e.what() << "\n";
        return;
    }

    sudoku.printBoard("Original Puzzle");

    if (!sudoku.isValid()) {
        std::cerr << "\n[Error] The puzzle is invalid.\n";
        return;
    }

    if (sudoku.solveStepByStep()) {
        sudoku.printBoard("\nFinal Solution");
    } else {
        std::cout << "\nNo solution exists.\n";
    }
}

// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Reads a puzzle and reports the total number of solutions.
 */
static void runCountSolutions() {
    printBanner("Count All Solutions");

    Sudoku sudoku;
    try {
        sudoku.loadPuzzle();
    } catch (const std::exception& e) {
        std::cerr << "\n[Error] " << e.what() << "\n";
        return;
    }

    sudoku.printBoard("Puzzle");

    if (!sudoku.isValid()) {
        std::cerr << "\n[Error] The puzzle is invalid.\n";
        return;
    }

    std::cout << "Enter a search limit (e.g. 100 — prevents very long waits): ";
    int limit{};
    std::cin >> limit;
    if (limit <= 0) limit = 100;

    std::cout << "\nCounting solutions (up to " << limit << ")...\n";
    int count = sudoku.countSolutions(limit);

    if (count == 0) {
        std::cout << "  → No solution exists.\n";
    } else if (count == 1) {
        std::cout << "  → Unique solution found (as expected for a well-formed puzzle).\n";
    } else if (count >= limit) {
        std::cout << "  → At least " << limit << " solutions found (limit reached).\n";
    } else {
        std::cout << "  → " << count << " solutions found.\n";
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Main
// ─────────────────────────────────────────────────────────────────────────────

int main() {
    std::cout << "\n";
    std::cout << "  ███████╗██╗   ██╗██████╗  ██████╗ ██╗  ██╗██╗   ██╗\n";
    std::cout << "  ██╔════╝██║   ██║██╔══██╗██╔═══██╗██║ ██╔╝██║   ██║\n";
    std::cout << "  ███████╗██║   ██║██║  ██║██║   ██║█████╔╝ ██║   ██║\n";
    std::cout << "  ╚════██║██║   ██║██║  ██║██║   ██║██╔═██╗ ██║   ██║\n";
    std::cout << "  ███████║╚██████╔╝██████╔╝╚██████╔╝██║  ██╗╚██████╔╝\n";
    std::cout << "  ╚══════╝ ╚═════╝ ╚═════╝  ╚═════╝ ╚═╝  ╚═╝ ╚═════╝ \n";
    std::cout << "                    S O L V E R\n";
    std::cout << "       Backtracking + MRV Heuristic  |  C++17\n";

    bool running = true;
    while (running) {
        std::cout << "\n"
                  << "┌─────────────────────────────────────┐\n"
                  << "│              MAIN  MENU              │\n"
                  << "├─────────────────────────────────────┤\n"
                  << "│  1. Solve a puzzle (console input)   │\n"
                  << "│  2. Solve a puzzle (from file)       │\n"
                  << "│  3. Generate a random puzzle         │\n"
                  << "│  4. Solve step-by-step               │\n"
                  << "│  5. Count number of solutions        │\n"
                  << "│  6. Exit                             │\n"
                  << "└─────────────────────────────────────┘\n"
                  << "  Enter your choice: ";

        int choice{};
        if (!(std::cin >> choice)) {
            // Handle non-integer input gracefully
            std::cin.clear();
            flushCin();
            std::cerr << "[Error] Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: runConsoleInput();    break;
            case 2: runFileInput();       break;
            case 3: runGenerate();        break;
            case 4: runStepByStep();      break;
            case 5: runCountSolutions();  break;
            case 6:
                std::cout << "\nGoodbye! Keep solving. 🎯\n\n";
                running = false;
                break;
            default:
                std::cerr << "[Error] Invalid choice. Please enter 1–6.\n";
        }
    }

    return 0;
}
