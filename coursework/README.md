# Coursework. LZ77 Compression

## Task

Implement the LZ77 algorithm without a window: a match may start anywhere in the already processed text.
Variant: E, LZ77.

## Input and output

- `compress <text>`: the text consists of lowercase latin letters. Output: the triplets `offset length char` that encode it, one per line. If a triplet reaches the end of the text, its character is omitted.
- `decompress <triplets>`: the triplets of a compressed text, the last one possibly without a character. Output: the decoded text.
- Tokens are separated by any whitespace. An unknown command exits with code 1.

## Algorithm

The text is split greedily into phrases.
At position $i$ the encoder finds the longest prefix of the suffix $T[i..]$ that also starts at some position $j < i$, outputs the triplet $(i - j, L, T[i + L])$ and moves to $i + L + 1$; with no match the triplet is $(0, 0, T[i])$.
The match may overlap position $i$ (for `aaaa` the second triplet is `1 3`), and of all equally long matches the nearest one is taken, so the output is unique.

All suffixes of the text are sorted once into a suffix array by prefix doubling: after round $k$ the suffixes are ordered by their first $2^k$ letters, and each round is one counting sort.

1. Suffixes that start before $i$ are the earlier suffixes. Of them, the longest common prefix with $T[i..]$ is reached by the nearest earlier suffix above or below $T[i..]$ in the suffix array. These two neighbours of every suffix are found once with a stack, and both common prefixes are compared letter by letter: this gives $L$.
2. The suffixes that start with the same $L$ letters as $T[i..]$ form a contiguous block of the suffix array. Its borders are found by exponential search from the position of $T[i..]$.
3. A maximum segment tree over the suffix array stores the start of every processed suffix. Its maximum over the block is the nearest earlier occurrence $j$.

The decoder copies the letters one by one from $j$, which handles overlapping copies correctly.

| | Complexity |
| --- | --- |
| Time | $O(n \log n)$ for `compress`: $O(\log n)$ rounds of the suffix array, $O(\log n)$ per tree update and per block; $O(n)$ for `decompress` |
| Memory | $O(n)$: the suffix array, its inverse, the two neighbour arrays and the segment tree |

## Files

| Path | Content |
| --- | --- |
| `include/triplet.hpp` | `Triplet`: offset, length and the optional next letter |
| `include/suffix_array.hpp`, `src/suffix_array.cpp` | `buildSuffixArray`: prefix doubling with counting sort |
| `include/max_tree.hpp`, `src/max_tree.cpp` | `MaxTree`: point update and range maximum |
| `include/encoder.hpp`, `src/encoder.cpp` | `compress`: phrases from the suffix array, nearest sources from the tree |
| `include/decoder.hpp`, `src/decoder.cpp` | `decompress` |
| `include/triplet_io.hpp`, `src/triplet_io.cpp` | `readTriplets` and `writeTriplets` |
| `app/main.cpp` | `coursework_main`: reads the command and runs the encoder or the decoder |
| `solution.cpp` | `coursework_solution`: the same program in one file for the checker |
| `tests/` | unit tests for every module (the suffix array against sorting, the tree against a linear scan, `compress` against a naive encoder on random, periodic and Fibonacci texts, round trips) and e2e tests on `tests/data/NN.in` and `NN.out` for both binaries |
| `benchmark/` | `coursework_benchmark` (the encoder against the naive one, the decoder, round trip check), `generator.py`, `run.sh` |

## Build and run

Use a standard C++20 compiler.

```bash
make build LAB=coursework
make run LAB=coursework < coursework/tests/data/01.in
make run LAB=coursework APP=solution < coursework/tests/data/01.in
make test LAB=coursework
make bench LAB=coursework
```

`make bench` builds the release preset and runs `benchmark/run.sh`: for random texts of $10^3$ to $10^6$ letters over alphabets of 26 and 2 letters (fixed seed) it prints the number of triplets and the median of 5 runs of the encoder and the decoder, and checks that decoding restores the text.
For $n \le 5 \cdot 10^4$ it also runs the naive encoder, which compares the phrase with every earlier position, and checks that both encoders produce the same triplets.
A single input can be generated and measured by hand:

```bash
python3 coursework/benchmark/generator.py 100000 26
make run LAB=coursework APP=benchmark PRESET=release < coursework/benchmark/tests.txt
```

## Example

Input (`tests/data/01.in`):

```text
compress
abracadabra
```

Output:

```text
0 0 a
0 0 b
0 0 r
3 1 c
2 1 d
7 4
```

Input (`tests/data/02.in`):

```text
decompress
0 0 a
0 0 b
0 0 r
3 1 c
2 1 d
7 4
```

Output:

```text
abracadabra
```
