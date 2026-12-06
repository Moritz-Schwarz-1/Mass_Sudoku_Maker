# Sudoku_Creator
## About
The program will create a number of sudokus specified by the user and store it in `sudokus.txt` (see examples.txt for format style).
The Algorithm will always try to remove as many numbers as possible (making sure each sudoku still has got only ONE unique solution). If the uniqueness is lost after a removal, the hole is refilled and the algorithm goes on to the next square.

## Benchmark
I let the program create 1000 Sudokus with the following results <br>

### Test environment <br>
- **Processor** : AMD Ryzen 5 7535HS
- **Memory** : 16 GB DDR5 RAM
- **OS** : Fedora Linux 44 (KDE)
- **Compiler** : gcc 16.2.1
- **Compiler Flags** : -O2

### Results
- **Sudokus Created** : 1000
- **Time spent total** : ~40 seconds
- **Sudoku throughput** : ~25 Sudokus / second 

### Clue Distribution

- **28 - 26 Clues** : 163 Sudokus
- **25 - 23 Clues** : 809 Sudokus
- **22 Clues**      : 24 Sudokus
- **21 Clues**      : 4 Sudokus 

_Please note that these results (especially the times) are machine depended. While you can roughly expect roughly the same clue distributions, the time spent may differ!_

## Getting started
1. Clone this repo into your desired directory <br> `git clone <repository-url> <destination>`
2. Navigate to the project directory <br> `cd sudoku_creator`
3. Compile the program using make <br> `make`
4. Run the program <br> `./sudoku_creator`

## How to read the sudokus.txt file?
The Program pastes each sodoku into a single line followed by the amount of empty cells in the corresponding puzzle after a `#`. The puzzles are converted row by row into the single line (See examples.txt to see how the format looks like).

## Command line arguments
Use the flag `--help` or `-h` for help

## Requirements

* GCC <br>
* GNU Make


