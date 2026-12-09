# Lab 7. Matrix Traversal

## Task

Find a path from the top row of a matrix of natural numbers to its bottom row with the minimal total penalty.
From a cell the path moves to one of the three neighbouring cells of the next row, and every visited cell $(i, j)$ adds its value $A_{i,j}$ to the penalty.
Variant: dynamic programming, problem E.5.

## Input and output

- Input: $n$ and $m$ ($2 \le n, m \le 1000$), then $n$ rows of $m$ numbers. Numbers are separated by any whitespace.
- Output: the minimal penalty on the first line and the $n$ cells of an optimal path as `(row,column)` on the second line, rows and columns counted from 1.
- If several paths are optimal, the path ending in the leftmost column is printed, and every step back goes to the leftmost of the best previous cells.
- Cell values and totals are exact decimal integers. The reader also accepts signed costs and single-row or single-column matrices. Empty dimensions and malformed tokens exit with code 1.

## Algorithm

Let $D_{i,j}$ be the minimal penalty of a path from the top row to cell $(i, j)$:

$$D_{1,j} = A_{1,j}, \qquad D_{i,j} = A_{i,j} + \min(D_{i-1,j-1}, D_{i-1,j}, D_{i-1,j+1}),$$

where the neighbours outside the matrix are skipped. The answer is $\min_j D_{n,j}$.
To recover the path, start at the leftmost minimum in the last row and choose the cheapest neighbouring cell in each preceding row. Scanning from left to right resolves ties consistently.

| | Complexity |
| --- | --- |
| Time | $O(n \cdot m)$: three candidates per cell, in arithmetic operations |
| Memory | $O(n \cdot m)$: the accumulated penalties, in table entries |

The table reuses the input matrix. For integers with up to $d$ decimal digits, addition and comparison take $O(d)$ time and each entry occupies $O(d)$ space.

## Files

| Path | Content |
| --- | --- |
| `include/min_path.hpp`, `src/min_path.cpp` | `findMinPath`: the DP and the path restoration |
| `include/traversal.hpp`, `src/traversal.cpp` | `readMatrix` (parsing and validation), `writePath` (penalty and 1-based coordinates) |
| `app/main.cpp` | `lab7_main`: reads stdin, writes the answer to stdout |
| `solution.cpp` | `lab7_solution`: the same program in one file for the checker |
| `tests/` | unit tests (including random matrices against brute force) and e2e tests on `tests/data/NN.in` and `NN.out` for both binaries |
| `benchmark/` | `lab7_benchmark` (DP against brute force over all paths), `generator.py`, `run.sh` |

## Build and run

Use a standard C++20 compiler.

```bash
make build LAB=lab7
make run LAB=lab7 < lab7/tests/data/01.in
make run LAB=lab7 APP=solution < lab7/tests/data/01.in
make test LAB=lab7
make bench LAB=lab7
```

`make bench` builds the release preset and runs `benchmark/run.sh`: for square matrices of size 8 to 1000 with values from 1 to 1000 (fixed seed) it prints the median of 5 runs for the DP.
For sizes up to 14, where there are at most $3 \cdot 10^7$ paths, it also runs the brute force over all paths and compares the penalties.
A single input can be generated and measured by hand:

```bash
python3 lab7/benchmark/generator.py 500 500
make run LAB=lab7 APP=benchmark PRESET=release < lab7/benchmark/tests.txt
```

## Example

Input (`tests/data/01.in`):

```text
3 3
3 1 2
7 4 5
8 6 3
```

Output:

```text
8
(1,2) (2,2) (3,3)
```
