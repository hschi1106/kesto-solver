# kesto-solver

`kesto-solver` is a C++20 solver for rectangular simultaneous block puzzles. A move
applies one direction (`U`, `D`, `L`, or `R`) to every block: each block moves one
cell when the destination is in bounds, is not a wall, and is not occupied by a
block that remains in place. The puzzle is solved when the set of block cells
matches the set of target cells.

The solver supports breadth-first search and A* search with several heuristic
modes. It can also emit simple CSV benchmark data.

## Requirements

- CMake 3.16 or newer
- A C++20 compiler

## Build

```sh
cmake -S . -B build
cmake --build build
```

This builds:

- `build/kesto-solver`
- `build/tests/kesto_tests`

## Run Tests

```sh
ctest --test-dir build --output-on-failure
```

The tests exercise map parsing, movement transitions, BFS, A*, pruning, and the
sample maps in `tests/maps`.

## Usage

```sh
./build/kesto-solver \
  --input tests/maps/map07.txt \
  --algo astar \
  --prune on
```

Required options:

- `--input <path>`: path to a rectangular map file.
- `--algo bfs|astar`: search algorithm.
- `--prune on|off`: enable or disable wall-component feasibility pruning.

Optional options:

- `--heuristic zero|nearest|max_matching|sum_matching|combined|auto`: A*
  heuristic mode. Defaults to `auto`.
- `--benchmark`: write a CSV header and one result row to stderr.

On success, the program prints the solution path to stdout as a string of
`U`, `D`, `L`, and `R` moves. If the puzzle has no solution, it prints
`UNSOLVABLE` and exits with status code `2`.

Example benchmark run:

```sh
./build/kesto-solver \
  --input tests/maps/map07.txt \
  --algo astar \
  --heuristic auto \
  --prune on \
  --benchmark
```

## Map Format

Each input file must contain a rectangular grid: at least one non-empty row, and
every row must contain the same number of characters.

| Character | Meaning |
| --- | --- |
| `.` | Empty cell |
| `#` | Wall |
| `B` | Starting block |
| `T` | Target |
| `X` | Starting block already on a target |

The number of starting blocks must equal the number of targets. Walls cannot
overlap blocks or targets.

Example:

```txt
........
..B.....
........
..T.....
........
..B.....
..T.....
........
```

## Project Layout

- `src/board.*`: board representation, parsing, rendering, and directions.
- `src/transition.*`: movement rules.
- `src/solver.*`: BFS and A* implementations.
- `src/heuristic.*`: A* heuristic modes.
- `src/pruning.*`: wall-component feasibility pruning.
- `src/replay.*`: solution path replay.
- `tests/`: parser, transition, solver tests, and sample maps.
