# Lab 8. Topological Sort

## Task

Order $N$ objects so that every constraint "A must be before B" holds, or report that no such order exists.
Variant: greedy algorithms, problem F.6.

## Input and output

- Input: $N$ and $M$, then $M$ constraints `A B` ($1 \le A, B \le N$). Numbers are separated by any whitespace.
- Output: the objects of a valid order on one line separated by spaces, or `-1` if no order exists (a constraint `A A` makes it impossible too).
- Of all valid orders the lexicographically smallest one is printed, so the answer is unique.
- Missing numbers or an object outside $[1, N]$ exit with code 1.

## Algorithm

Each constraint is a directed edge $A \to B$; a valid order exists exactly when this graph has no cycle.
Kahn's algorithm builds the order greedily: an object is ready when all of its predecessors are placed, i.e. it has no incoming edges left.
`topologicalSort` keeps the ready objects in a min-heap, places the smallest one and removes its outgoing edges, which may make new objects ready.

The greedy choice is safe: the first object of any valid order has no incoming edges, so no valid order can start with a number smaller than the smallest ready object, and that object does start one.
After it is placed, the remaining objects form the same task of a smaller size.
If the heap becomes empty before all $N$ objects are placed, every remaining object still has a predecessor among the remaining ones, so they contain a cycle and the answer is `-1`.

| | Complexity |
| --- | --- |
| Time | $O(N \log N + M)$: every object enters and leaves the heap once, every edge is removed once |
| Memory | $O(N + M)$: adjacency lists, incoming edge counters, heap and order |

A plain FIFO queue gives some valid order in $O(N + M)$; the heap makes it the smallest one.

## Files

| Path | Content |
| --- | --- |
| `include/topological_sort.hpp`, `src/topological_sort.cpp` | `topologicalSort`: Kahn's algorithm with a min-heap |
| `include/ordering.hpp`, `src/ordering.cpp` | `readGraph` (constraints as zero-based adjacency lists), `writeOrder` (1-based objects or `-1`) |
| `app/main.cpp` | `lab8_main`: reads stdin, writes the answer to stdout |
| `solution.cpp` | `lab8_solution`: the same program in one file for the checker |
| `tests/` | unit tests (including random graphs against all permutations) and e2e tests on `tests/data/NN.in` and `NN.out` for both binaries |
| `benchmark/` | `lab8_benchmark` (heap greedy against a linear scan for the smallest ready object and against all permutations), `generator.py`, `run.sh` |

## Build and run

Use a standard C++20 compiler.

```bash
make build LAB=lab8
make run LAB=lab8 < lab8/tests/data/01.in
make run LAB=lab8 APP=solution < lab8/tests/data/01.in
make test LAB=lab8
make bench LAB=lab8
```

`make bench` builds the release preset and runs `benchmark/run.sh`: for acyclic graphs with $N$ from 6 to $10^6$ and $M = 2N$ constraints (fixed seed) it prints the median of 5 runs, excluding input and output.
For $N \le 10^4$ it also runs the greedy algorithm that scans all objects for the smallest ready one in $O(N^2 + M)$, and for $N \le 9$ the search over all $N!$ permutations, and compares the orders.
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
