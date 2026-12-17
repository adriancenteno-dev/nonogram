# Nonogram in C++

Final project for the **Fundamentals of Programming (FOPR)** course at UPC, completed in the Q1 term of the 2024-25 academic year.

A [nonogram](https://en.wikipedia.org/wiki/Nonogram) (Picross) game for the terminal. The goal is to mark cells so that every row and column matches its clues. A clue `2 1` means a block of 2 marked cells, at least one gap, and then a block of 1.

## Build and run

```bash
g++ -Wall -o nonogram practica.cc
./nonogram
```

## Input format

1. Number of rows and number of columns.
2. For each row: how many clues it has, followed by the clues.
3. For each column: the same.
4. The game commands.

## Commands

Rows and columns are numbered from 1.

| Command | Action |
|---|---|
| `A row col` | Mark a cell with `X` |
| `E row col` | Unmark a cell |
| `B r1 c1 r2 c2` | Mark a rectangle |
| `F r1 c1 r2 c2` | Unmark a rectangle |
| `R` | Reset the board and the move counter |
| `S` | Show the board |
| `Z` | Quit the game |

## Example

A 3x3 board whose solution is a square with an empty center:

```
3 3
1 3
2 1 1
1 3
1 3
2 1 1
1 3
B 1 1 3 3
E 2 2
Z
```

Final output:

```
   1  2  3  
   --------
 1 |X  X  X | 3
 2 |X  .  X | 1 1
 3 |X  X  X | 3
   --------
   3  1  3 
      1    

Enhorabona! Has resolt el nonograma.
Nombre de moviments: 2
```

Program messages are in Catalan. The last two lines mean "Congratulations! You solved the nonogram" and "Number of moves: 2".

## Code structure

| Function | Description |
|---|---|
| `mostrar_tablero` | Prints the board and clues |
| `marcar_desmarcar_casilla` | Changes a single cell |
| `marcar_desmarcar_grupo` | Changes a rectangle of cells |
| `verifica` | Checks whether the board matches the clues |
| `main` | Reads the data and runs the game |

## Known limitations

- Coordinates and input format are not validated.
- If a column has more clues than every row, not all of them are displayed.
- `verifica` may accept a line with missing blocks if it ends in `X`.
- After solving the puzzle, one more character must be entered for the congratulations message to appear.

## Author

Adrián Centeno Castro
