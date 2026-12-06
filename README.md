# Sudoku_Creator
## About
This is a small project to sharpen my C skills. 
The program will create a number of sudokus specified by the user and store it in `sudokus.txt` in the same ways as in `examples.txt`.
The Algorithm will always try to remove all 81 numbers from a sudoku - refilling the hole if uniqueness is lost - to make the puzzles as challenging as possible.

## Benchmark
**Test environment** <br>
- **Processor** AMD Ryzen 5 7535HS
- **Memory** 16 GB DDR5 RAM
- **OS** Fedora Linux 44 (KDE)
- **Compiler** gcc 16.2.1

For 1000 Sudokus, the generator took about 40 seconds. <br>
roughly 80% of the sudokus had 55 - 58 removed numbers, another 10% had less, 24 sudokus had 59 holes and 4 sudokus had 60 holes.
  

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


