cmake_minimum_required(VERSION 3.14)

# ─────────────────────────────────────────────────────────────────────────────
# Project definition
# ─────────────────────────────────────────────────────────────────────────────
project(SudokuSolver
    VERSION     1.0.0
    DESCRIPTION "A portfolio-quality Sudoku Solver using Backtracking + MRV"
    LANGUAGES   CXX
)

# ─────────────────────────────────────────────────────────────────────────────
# Require C++17
# ─────────────────────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)   # Prefer -std=c++17 over -std=gnu++17

# ─────────────────────────────────────────────────────────────────────────────
# Compiler warnings (applied to our target only, not to dependencies)
# ─────────────────────────────────────────────────────────────────────────────
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
)

# ─────────────────────────────────────────────────────────────────────────────
# Source files
# ─────────────────────────────────────────────────────────────────────────────
set(SOURCES
    src/main.cpp
    src/Sudoku.cpp
)

set(HEADERS
    src/Sudoku.h
)

# ─────────────────────────────────────────────────────────────────────────────
# Executable target
# ─────────────────────────────────────────────────────────────────────────────
add_executable(sudoku ${SOURCES} ${HEADERS})

# Make the src/ directory visible as an include path so that
# #include "Sudoku.h" resolves correctly from any sub-directory.
target_include_directories(sudoku PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ─────────────────────────────────────────────────────────────────────────────
# Build-type specific flags
# ─────────────────────────────────────────────────────────────────────────────
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING
        "Build type (Debug / Release / RelWithDebInfo / MinSizeRel)" FORCE)
endif()

target_compile_options(sudoku PRIVATE
    $<$<CONFIG:Debug>:   -O0 -g3 -fsanitize=address,undefined>
    $<$<CONFIG:Release>: -O2>
)

target_link_options(sudoku PRIVATE
    $<$<CONFIG:Debug>: -fsanitize=address,undefined>
)

# ─────────────────────────────────────────────────────────────────────────────
# Install rules (optional — useful for packaging)
# ─────────────────────────────────────────────────────────────────────────────
install(TARGETS sudoku DESTINATION bin)

# ─────────────────────────────────────────────────────────────────────────────
# Status summary
# ─────────────────────────────────────────────────────────────────────────────
message(STATUS "──────────────────────────────────────────")
message(STATUS "Project  : ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Compiler : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Standard : C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build    : ${CMAKE_BUILD_TYPE}")
message(STATUS "──────────────────────────────────────────")
