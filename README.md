# CE101 – LeetCode 121: Best Time to Buy and Sell Stock

**Student:** Manal Azeem · **Student ID:** 250170526 · CE101 – Algorithms and Computer Programming I

Analysis and optimization of a C solution for
[LeetCode 121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/):
buy once, sell once on a later day, return the largest non-negative profit.

The starter program checks every buy/sell pair, so it takes **O(n²) time and O(n) extra memory**.
A single pass that remembers the cheapest price so far gives the same answers in
**O(n) time and O(1) extra memory**. The full written answers are in [`report.pdf`](report.pdf).

## Files

| File | What it is |
| --- | --- |
| `original.c` | Starter program, exactly as given in the handout |
| `optimized_time.c` | One-pass solution, O(n) time / O(1) space, with tests and a random cross-check |
| `optimized_space.c` | Starter's pair-checking idea without the `bestForBuy` array, O(n²) time / O(1) space |
| `extras/original_extra_tests.c` | Starter algorithm unchanged, with trace output (Q3d) and two new inputs (Q3e) |
| `extras/benchmark.c` | Times the original vs the one-pass version at n = 1,000 / 10,000 / 100,000 |
| `screenshots/test_original.png` | Compile and run of `original.c` |
| `screenshots/extra_tests.png` | Extra tests, trace, and runs of both optimized versions |
| `report.pdf` | Answers to Questions 1–5 and the AI-use disclosure |

**Why `optimized_space.c` is a separate file:** `optimized_time.c` already uses O(1) extra space,
the minimum possible. `optimized_space.c` shows the memory fix on its own: same O(n²) pair
checking as the original, but with one running maximum instead of an n-element array.

## Build and run

Requires GCC (or any C99 compiler).

```bash
gcc -std=c99 -Wall -Wextra original.c -o original && ./original
gcc -std=c99 -Wall -Wextra optimized_time.c -o optimized_time && ./optimized_time
gcc -std=c99 -Wall -Wextra optimized_space.c -o optimized_space && ./optimized_space
gcc -std=c99 -Wall -Wextra extras/original_extra_tests.c -o original_extra_tests && ./original_extra_tests
gcc -std=c99 -Wall -Wextra extras/benchmark.c -o benchmark && ./benchmark
```

On Windows, run `original.exe` instead of `./original`. All files compile with no warnings.

## Results

| Input | Expected | `original.c` | `optimized_time.c` | `optimized_space.c` |
| --- | --- | --- | --- | --- |
| `{7, 1, 5, 3, 6, 4}` | 5 | 5 | 5 | 5 |
| `{7, 6, 4, 3, 1}` | 0 | 0 | 0 | 0 |
| `{5}` (edge case) | 0 | 0 | 0 | 0 |
| `{3, 8, 1, 4}` (max before min) | 5 | 5 | 5 | 5 |

`optimized_time.c` also matches a brute-force check on 10,000 random arrays (0 mismatches).

## Complexity

| Version | Time | Auxiliary space |
| --- | --- | --- |
| `original.c` | O(n²) | O(n) |
| `optimized_space.c` | O(n²) | O(1) |
| `optimized_time.c` | O(n) | O(1) |

Measured with `extras/benchmark.c` (GCC 13.3.0, no optimization flag, Linux x86-64 VM, Intel Xeon 2.30 GHz):

| n | Original | One-pass |
| --- | --- | --- |
| 1,000 | 0.695 ms | 0.0012 ms |
| 10,000 | 63.7 ms | 0.012 ms |
| 100,000 | 6,760 ms | 0.117 ms |

Times vary by machine; the growth pattern does not (≈100× per 10× n vs ≈10× per 10× n).

## AI use

This work was Assisted with cluade  (Anthropic) and verified by compiling and running every
program. 
