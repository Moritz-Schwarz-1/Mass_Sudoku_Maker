# Sudoku Mass Producer
## About
This is a sudoku mass producer. Its only goal is to... well mass produce sudokus. <br>
The program will create a number of sudokus specified by the user and store it in `sudokus.txt` (see examples.txt for format style).
The Algorithm will always try to remove as many numbers as possible (making sure each sudoku still has got only ONE unique solution). If the uniqueness is lost after a removal, the hole is refilled and the algorithm goes on to the next square.

## Benchmark
I let the program create 100,000 Sudokus with the following results <br>

### Test environment <br>
- **Processor** : AMD Ryzen 5 7535HS
- **Memory** : 16 GB DDR5 RAM
- **OS** : Fedora Linux 44 (KDE)
- **Compiler** : gcc 16.2.1
- **Compiler Flags** : -O3

### Results
- **Sudokus Created** : 100,000
- **Time spent total** : ~4 Minutes (263 Seconds)
- **Sudoku throughput** : ~380 Sudokus / second 

### Clue Distribution

- **29 Clues** : 0.01% of Sudokus
- **28 - 26 Clues** : 15% of Sudokus
- **25 - 23 Clues** : 81% of Sudokus
- **22 Clues**      : 3.3% of Sudokus
- **21 Clues**      : 0.2% of Sudokus
- **20 Clues** : 0.005% of Sudokus

  (Percentages were rounded so they don't add up to 100%)

_Please note that these results (especially the times) are machine depended. While you can expect roughly the same clue distributions, the time spent may differ!_

## Getting started
1. Clone this repo into your desired directory <br> `git clone <repository-url> <destination>`
2. Navigate to the project directory <br> `cd sudoku_creator`
3. Compile the program using make <br> `make`
4. Run the program <br> `./sudoku_creator`

## How to read the sudokus.txt file?
The Program pastes each sudoku into a single line followed by the amount of empty cells in the corresponding puzzle after a `#`. The puzzles are converted row by row into the single line (See examples.txt to see how the format looks like).

## Usage
The Program can be executed in two different ways. 
1. `./sudoku_creator` (without any flags) starts a guided series of prompts in the terminal to get the parameters (like the amount of sudokus). <br>
2. `./sudoku_creator [Flags...]` skips this menu and starts generating the sudokus directly. Execute `./sudoku_creator -h` to list all flags and their usage.

## How the algorithm works
The algorithm starts by creating a randomly solved sudoku. It then tries to remove n numbers in a random order (where n = 81 if unspecified or max-diff). <br>
Removing a number does:
1. Replace the currently stored number in the square with a 0.
2. Check whether the sudoku still has got only one solution.
3. If there is still only one solution, keep the hole, otherwise refill it.

## Requirements

* GCC <br>
* GNU Make


