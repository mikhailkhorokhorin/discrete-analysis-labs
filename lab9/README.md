# Lab 9. Bellman–Ford Shortest Path

## Task

Find the length of the shortest path from vertex `start` to vertex `finish` in a weighted graph with the Bellman–Ford algorithm.
Weights may be negative, there are no negative cycles.
Variant: graphs, problem C.5.

## Input and output

- Input: `n m start finish` ($1 \le n \le 3 \cdot 10^5$, $1 \le m \le 10^5$), then $m$ edges `u v w` ($-10^9 \le w \le 10^9$). Vertices are counted from 1, numbers are separated by any whitespace.
- Output: the length of the shortest path, or `No solution` if `finish` is unreachable. The path from a vertex to itself has length 0.
- Every edge `u v w` is the arc $u \to v$. The statement calls the graph undirected, but an undirected edge of negative weight would be a negative cycle $u \to v \to u$, and the example has one; only the directed reading gives its answer 5.
- Weights fit in `int`, distances are `long long`: a simple path has at most $10^5$ edges, so $|d| \le 10^{14}$. Missing numbers or a vertex outside $[1, n]$ exit with code 1.

## Algorithm

`distance[v]` is the length of the best path from `start` to `v` found so far: 0 for `start`, infinity for the others.
Relaxing the arc $u \to v$ means `distance[v] = min(distance[v], distance[u] + w)`.
Bellman–Ford relaxes all arcs in passes: after pass $k$ every path of at most $k$ arcs is taken into account.
Without negative cycles a shortest path is simple and has at most $n - 1$ arcs, so $n - 1$ passes are enough.

`bellmanFord` relaxes in a pass only the arcs of vertices whose distance changed in the previous pass; all other arcs cannot give anything new.
These vertices are kept in a queue, a flag keeps each of them there once. The size of the queue at the start of a pass is the number of vertices of this pass, vertices added meanwhile go to the next one.
The search stops when the queue is empty or after $n - 1$ passes. Only reached vertices enter the queue, so infinity is never added to a weight.

| | Complexity |
| --- | --- |
| Time | $O(n \cdot m)$ in the worst case: at most $n - 1$ passes, each looks at every arc at most once |
| Memory | $O(n + m)$: adjacency lists, distances, flags and queue |

## Files

| Path | Content |
| --- | --- |
| `include/bellman_ford.hpp`, `src/bellman_ford.cpp` | `bellmanFord`: passes over the arcs of changed vertices |
| `include/paths.hpp`, `src/paths.cpp` | `readProblem` (graph as zero-based adjacency lists, `start`, `finish`), `writeDistance` (length or `No solution`) |
| `app/main.cpp` | `lab9_main`: reads stdin, writes the answer to stdout |
| `solution.cpp` | `lab9_solution`: the same program in one file for the checker |
| `tests/` | unit tests (including every pair of vertices of random graphs against Floyd–Warshall) and e2e tests on `tests/data/NN.in` and `NN.out` for both binaries |
| `benchmark/` | `lab9_benchmark` (queue passes against full passes over all arcs and against all simple paths), `generator.py`, `run.sh` |

## Build and run

Use a standard C++20 compiler.

```bash
make build LAB=lab9
make run LAB=lab9 < lab9/tests/data/01.in
make run LAB=lab9 APP=solution < lab9/tests/data/01.in
make test LAB=lab9
make bench LAB=lab9
```

`make bench` builds the release preset and runs `benchmark/run.sh` on graphs of different shapes (fixed seed): a complete graph, a forward and a reverse chain, a ring and a fan of improving paths into one hub.
It prints the median of 5 runs, excluding input and output.
For $n \le 5000$ it also runs the classic full passes over all arcs with an early stop, and for $n \le 9$ the search over all simple paths, and compares the lengths.
A single input can be generated and measured by hand:

```bash
python3 lab9/benchmark/generator.py reverse 3000 > lab9/benchmark/tests.txt
make run LAB=lab9 APP=benchmark PRESET=release < lab9/benchmark/tests.txt
```

## Example

Input (`tests/data/01.in`):

```text
5 6 1 5
1 2 2
1 3 0
3 2 -1
2 4 1
3 4 4
4 5 5
```

Output:

```text
5
```

The path is $1 \to 3 \to 2 \to 4 \to 5$ with length $0 - 1 + 1 + 5 = 5$.
