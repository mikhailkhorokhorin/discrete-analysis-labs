# Lab 8. Topological Sort

## Task

Order $N$ objects so that every constraint "A must be before B" holds, or report that no such order exists.
Variant: greedy algorithms, problem F.6.

## Input and output

- Input: $N$ and $M$, then $M$ constraints `A B` ($1 \le A, B \le N$). Numbers are separated by any whitespace.
- Output: the objects in a valid order on one line separated by spaces, or `-1` if the constraints contain a cycle (a constraint `A A` is a cycle too). For $N = 0$ the line is empty.
- Of all valid orders the lexicographically smallest one is printed, so the answer is unique.
- Invalid input (a token that is not a non-negative 64-bit number, an object outside $[1, N]$, fewer than $M$ constraints) stops the program with `ERROR: <reason>` on stderr and exit code 1.

## Algorithm

The constraints form a directed graph with an edge $A \to B$ for every constraint; a valid order exists exactly when this graph has no cycle.
Kahn's algorithm builds the order greedily: it keeps the objects whose predecessors are all placed, takes one of them, places it and removes its outgoing edges.
Here the available objects are kept in a min-heap and the smallest one is always taken.
This choice is safe: the smallest available object can start some valid order of the remaining objects, and no valid order can start with a smaller number, so the result is the lexicographically smallest valid order.
After it is placed, the remaining objects with their constraints form the same task of a smaller size, so the same argument applies at every step.
A FIFO queue also produces a valid order in $O(N + M)$ time. The min-heap guarantees the lexicographically smallest order.
If the heap becomes empty before all $N$ objects are placed, the remaining graph contains a directed cycle and the answer is `-1`.
The graph is stored as adjacency lists, and the algorithm uses no recursion.

| | Complexity |
| --- | --- |
| Time | $O(N \log N + M)$: every object enters and leaves the heap once, every edge is processed once |
| Memory | $O(N + M)$: the constraints, the adjacency lists, the in-degrees and the heap |

## Files

| Path | Content |
| --- | --- |
| `include/topological_sort.hpp`, `src/topological_sort.cpp` | `topologicalSort`: Kahn's algorithm with a min-heap |
| `include/ordering.hpp`, `src/ordering.cpp` | input parsing and validation, `formatOrder`, `runOrdering` |
| `app/main.cpp` | `lab8_main`: reads stdin, writes the order to stdout |
| `solution.cpp` | `lab8_solution`: the same program in one file for the checker |
| `tests/` | unit tests (including random graphs against brute force over all permutations) and e2e tests on `tests/data/NN.in` and `NN.out` for both binaries |
| `benchmark/` | `lab8_benchmark` (min-heap greedy against the naive greedy scan), `generator.py`, `run.sh` |

## Build and run

```bash
make build LAB=lab8
make run LAB=lab8 < lab8/tests/data/01.in
make run LAB=lab8 APP=solution < lab8/tests/data/01.in
make test LAB=lab8
make bench LAB=lab8
```

`make bench` builds the release preset and runs `benchmark/run.sh`: for random acyclic graphs with $N$ from $10^3$ to $10^6$ objects and $M = 2N$ constraints (fixed seed) it prints the median of 5 runs.
For $N \le 10^4$ it also runs the naive greedy algorithm, which scans all objects for the smallest available one in $O(N^2 + M)$, and checks that both orders are equal.
A single input can be generated and measured by hand:

```bash
python3 lab8/benchmark/generator.py 100000 200000
make run LAB=lab8 APP=benchmark PRESET=release < lab8/benchmark/tests.txt
```

## Example

Input (`tests/data/01.in`):

```text
3 2
1 2
2 3
```

Output:

```text
1 2 3
```
