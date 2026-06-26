# 🧩 SudokuSolver

> A portfolio-quality Sudoku Solver written in modern C++17 — clean OOP design,
> backtracking with MRV heuristic, random puzzle generation, and a fully
> interactive CLI.

---

## Table of Contents

1. [Project Overview](#project-overview)
2. [Features](#features)
3. [Algorithm](#algorithm)
4. [Complexity Analysis](#complexity-analysis)
5. [Folder Structure](#folder-structure)
6. [Prerequisites](#prerequisites)
7. [How to Compile](#how-to-compile)
8. [How to Run](#how-to-run)
9. [Sample Input & Output](#sample-input--output)
10. [Error Handling](#error-handling)
11. [Screenshots](#screenshots)
12. [Future Improvements](#future-improvements)
13. [License](#license)

---

## Project Overview

SudokuSolver is a command-line application that can:

- **Solve** any valid 9×9 Sudoku puzzle entered manually or read from a file.
- **Validate** a puzzle before solving to catch duplicate clues immediately.
- **Generate** random puzzles at three difficulty levels (easy / medium / hard)
  while guaranteeing a unique solution.
- **Count** the total number of distinct solutions for any given puzzle.
- **Visualise** the solving process step-by-step (backtracking trace mode).
- **Save** a solved board to a text file.

The project is designed to demonstrate:

| Concept | Where |
|---------|-------|
| Object-Oriented Design | `Sudoku` class with private helpers and a clean public API |
| Recursion | `backtrack()` and `countBacktrack()` |
| Bitmask Constraint Tracking | `rowMask()`, `colMask()`, `boxMask()` — O(1) lookups |
| MRV Heuristic | `findBestEmptyCell()` — reduces branching factor drastically |
| STL Containers | `std::array`, `std::vector`, `std::optional` |
| Modern C++17 | Structured bindings, `std::optional`, `if constexpr`, etc. |
| Error Handling | Exceptions with descriptive messages |

---

## Features

| # | Feature | Description |
|---|---------|-------------|
| 1 | Console Input | Enter a 9×9 puzzle row by row with guided prompts |
| 2 | File Input | Load a puzzle from a plain-text `.txt` file |
| 3 | Validator | Detects duplicate digits in rows, columns, and 3×3 boxes |
| 4 | Solver | Backtracking with MRV heuristic; reports "No solution" if unsolvable |
| 5 | Solution Counter | Counts distinct solutions up to a user-defined limit |
| 6 | Step-by-Step | Prints every placement and backtrack for educational tracing |
| 7 | Random Generator | Creates unique puzzles at easy / medium / hard difficulty |
| 8 | File Saver | Writes the solved board to a `.txt` file |

---

## Algorithm

### 1 — Backtracking

Backtracking is a depth-first search (DFS) strategy for constraint satisfaction
problems.  At each step it:

1. Picks an empty cell.
2. Tries each digit 1–9 that satisfies all three Sudoku constraints (row,
   column, 3×3 box).
3. Places the digit and recurses.
4. If the recursion returns `false` (dead end), it **undoes** the placement and
   tries the next candidate.
5. Returns `true` as soon as the entire board is filled.

```
backtrack():
    cell ← findBestEmptyCell()       // MRV heuristic
    if cell is None:
        return true                  // Puzzle solved!

    for each candidate in getCandidates(cell):
        board[cell] ← candidate
        if backtrack():
            return true
        board[cell] ← EMPTY          // Undo (backtrack)

    return false                     // Trigger backtrack in parent
```

### 2 — Bitmask Constraint Checking (O(1))

Instead of scanning 9 cells for every validity check, each row, column, and
box keeps its used-digits as a **bitmask** (a 10-bit integer).  Bit `d` is set
when digit `d` is already present.

```cpp
int forbidden = rowMask(r) | colMask(c) | boxMask(r, c);
bool safe = !((forbidden >> digit) & 1);  // O(1) check
```

This makes each candidate test a handful of CPU instructions instead of three
loops.

### 3 — MRV Heuristic (Minimum Remaining Values)

`findBestEmptyCell()` scans all empty cells and returns the one with the
**fewest legal candidates**.  Choosing the most-constrained cell first:

- Detects dead ends earlier (cells with 0 candidates fail immediately).
- Reduces the branching factor near the top of the recursion tree.
- Cuts the practical solve time by orders of magnitude on hard puzzles.

### 4 — Puzzle Generation

1. **Fill** an empty board with a complete, randomly-shuffled valid solution
   using the same backtracking solver with Fisher-Yates-shuffled digit order.
2. **Remove clues** one by one in random order, re-checking uniqueness after
   each removal via `countBacktrack(..., limit=2)`.  A clue is restored if
   removing it would allow more than one solution.

---

## Complexity Analysis

### Solving (Backtracking + MRV)

| Metric | Value | Notes |
|--------|-------|-------|
| **Worst-case time** | O(9^m) | m = number of empty cells; each cell can take up to 9 values |
| **Practical time** | Much better | MRV + bitmasks prune the tree aggressively |
| **Space** | O(m) | Recursion stack depth equals the number of empty cells (≤ 81) |

A typical hard Sudoku with ~56 empty cells is solved in **< 1 ms** with MRV
enabled.

### Puzzle Generation

| Phase | Complexity |
|-------|-----------|
| Fill board | O(9^m) worst case, fast in practice |
| Remove n clues | O(n × 9^m) — each removal triggers a uniqueness check |

For the default medium difficulty (removing ~51 clues) this takes < 1 second.

### Solution Counting

| Metric | Value |
|--------|-------|
| Time | O(S × 9^m) where S = number of solutions |
| Space | O(m) recursion stack |

---

## Folder Structure

```
SudokuSolver/
│
├── src/
│   ├── Sudoku.h        ← Class declaration, constants, type aliases
│   ├── Sudoku.cpp      ← Full class implementation
│   └── main.cpp        ← Interactive CLI menu and application entry point
│
├── sample_puzzle.txt   ← Example puzzle for file-input mode
├── README.md           ← This file
├── LICENSE             ← MIT License
├── .gitignore          ← Ignores build artifacts, IDE files, OS files
├── Makefile            ← GNU Make build (release + debug targets)
└── CMakeLists.txt      ← CMake build (supports Debug / Release configs)
```

---

## Prerequisites

| Tool | Minimum Version |
|------|----------------|
| g++ or clang++ | C++17 support (GCC 7+, Clang 5+) |
| GNU Make | 3.81+ (for Makefile build) |
| CMake | 3.14+ (for CMake build) |

---

## How to Compile

### Option A — GNU Make

```bash
# Build release binary → bin/sudoku
make

# Build debug binary with AddressSanitizer → bin/sudoku_debug
make debug

# Clean build artifacts
make clean
```

### Option B — CMake

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
# Binary: build/sudoku
```

### Option C — Single g++ command

```bash
g++ src/main.cpp src/Sudoku.cpp -std=c++17 -Wall -O2 -o sudoku
```

---

## How to Run

```bash
# Using Makefile
./bin/sudoku

# Using CMake output
./build/sudoku
```

You will see an interactive menu:

```
┌─────────────────────────────────────┐
│              MAIN  MENU              │
├─────────────────────────────────────┤
│  1. Solve a puzzle (console input)   │
│  2. Solve a puzzle (from file)       │
│  3. Generate a random puzzle         │
│  4. Solve step-by-step               │
│  5. Count number of solutions        │
│  6. Exit                             │
└─────────────────────────────────────┘
```

---

## Sample Input & Output

### Console / File Input Format

Supply 81 space- or newline-separated integers (0 = empty cell):

```
5 3 0 0 7 0 0 0 0
6 0 0 1 9 5 0 0 0
0 9 8 0 0 0 0 6 0
8 0 0 0 6 0 0 0 3
4 0 0 8 0 3 0 0 1
7 0 0 0 2 0 0 0 6
0 6 0 0 0 0 2 8 0
0 0 0 4 1 9 0 0 5
0 0 0 0 8 0 0 7 9
```

### Original Puzzle Output

```
            Original Puzzle
+-------+-------+-------+
| 5 3 · | · 7 · | · · · |
| 6 · · | 1 9 5 | · · · |
| · 9 8 | · · · | · 6 · |
+-------+-------+-------+
| 8 · · | · 6 · | · · 3 |
| 4 · · | 8 · 3 | · · 1 |
| 7 · · | · 2 · | · · 6 |
+-------+-------+-------+
| · 6 · | · · · | 2 8 · |
| · · · | 4 1 9 | · · 5 |
| · · · | · 8 · | · 7 9 |
+-------+-------+-------+
```

### Solved Puzzle Output

```
            Solved Puzzle
+-------+-------+-------+
| 5 3 4 | 6 7 8 | 9 1 2 |
| 6 7 2 | 1 9 5 | 3 4 8 |
| 1 9 8 | 3 4 2 | 5 6 7 |
+-------+-------+-------+
| 8 5 9 | 7 6 1 | 4 2 3 |
| 4 2 6 | 8 5 3 | 7 9 1 |
| 7 1 3 | 9 2 4 | 8 5 6 |
+-------+-------+-------+
| 9 6 1 | 5 3 7 | 2 8 4 |
| 2 8 7 | 4 1 9 | 6 3 5 |
| 3 4 5 | 2 8 6 | 1 7 9 |
+-------+-------+-------+
```

### Unsolvable Puzzle

```
No solution exists for the given puzzle.
```

---

## Error Handling

| Condition | Response |
|-----------|----------|
| Value outside [0–9] | `std::invalid_argument` with row/col info |
| Fewer than 81 values | `std::invalid_argument` with count |
| Non-integer input | Detected via `std::cin` fail-state, graceful message |
| Duplicate in row | Detected by `isRowValid()`, error message with row number |
| Duplicate in column | Detected by `isColValid()`, error message with column number |
| Duplicate in 3×3 box | Detected by `isBoxValid()`, error message with box origin |
| File not found | `std::runtime_error` with filename |
| Unsolvable puzzle | `solve()` returns `false` → "No solution exists" printed |

---

## Screenshots

> _Screenshots coming soon — run the app locally to see the interactive CLI in action!_

| Main Menu | Solved Puzzle |
|-----------|---------------|
| _placeholder_ | _placeholder_ |

<!--
To add real screenshots:
1. Run the app and capture your terminal (e.g. with a tool like `asciinema`,
   `termtosvg`, or a simple screenshot).
2. Save images under a `docs/screenshots/` folder.
3. Replace the placeholders above with:
   ![Main Menu](docs/screenshots/main-menu.png)
-->

---

## Future Improvements

- **GUI front-end** — Qt or SDL2 grid with animated solving.
- **Dancing Links (DLX)** — Donald Knuth's Algorithm X for exact-cover problems;
  faster on densely constrained boards.
- **Web API** — Expose the solver as a REST endpoint (Crow or Drogon framework).
- **Harder generation** — Add symmetry constraints and graded difficulty via
  number of backdoor cells.
- **Puzzle bank** — Ship with a library of 1000+ categorised puzzles loaded from
  an embedded SQLite database.
- **Benchmarking mode** — Time the solver on a suite of known-hard puzzles and
  report aggregate statistics.

---

## License

This project is licensed under the [MIT License](LICENSE) — free to use,
modify, and distribute with attribution.

---

## Author

Built as a portfolio project demonstrating clean C++17, algorithms, OOP design,
and problem-solving skills.

---

*"The art of problem solving is the art of finding the right constraints."*
