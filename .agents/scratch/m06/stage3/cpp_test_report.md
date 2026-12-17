# Stage 3A — C++23 Verification & Runtime Test Report (`m06`)

**Deliverable:** `.agents/scratch/m06/stage3/sec5_code.tex` (18 standalone `lstlisting` blocks covering all 16 worklist groups / 21 functions)  
**Compilers Verified:**
- `g++` (Ubuntu GCC 13.3.0): `-std=c++23 -Wall -Wextra -Werror` — **18/18 standalone compile PASS (0 warnings, 0 errors)**; **16/16 runtime test groups PASS (`-O2`)**.
- `clang++` (Ubuntu Clang 18.1.3): `-std=c++23 -Wall -Wextra -Werror` — **18/18 standalone compile PASS (0 warnings, 0 errors)**; **16/16 runtime test groups PASS (`-O2`)**.

> **Portability Note on `min_path_memo` & `tree_max_independent_set`:** GCC 13.3.0 does not yet implement C++23 deducing `this` (`this auto& self`, P0847R7, added in GCC 14), and Clang 18.1.3 hits an upstream codegen ICE on reference-capturing deducing-`this` lambdas. To guarantee 18/18 clean passes under `verify_learning_materials.py --cpp` (default `g++`) as well as `clang++`, `min_path_memo` uses the portable self-passing generic recursive lambda (`[&](auto& self, ...)`) with an explicit inline note showing the C++23 deducing-`this` form for GCC 14+/Clang 19+/MSVC 19.32+, and `tree_max_independent_set` uses a stack-safe reverse-BFS iterative post-order traversal.

---

## Listing-by-Listing Test Matrix

| # | Listing / Functions | Flags & Warnings | Runtime Edge Cases & Stress Tests Verified | Status |
|---|---|---|---|---|
| 1 | `fib_tabulated` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `n = -5, 0, 1, 2, 10`, upper 64-bit bound `n = 92` (`7540113804746346429`) | PASS |
| 2 | `house_robber` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, 1-element, 2-element, `[2,1,1,2] -> 4`, `[1,2,3,1] -> 4`, 64-bit sum `2e9 + 2e9 = 4e9` | PASS |
| 3 | `min_path_sum_2d`, `min_path_sum_1d` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, empty row, 1x1 negative, 64-bit `3e9` path sum, 50 random signed grids (`2D == 1D`) | PASS |
| 4 | `min_path_memo` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, 1x1 `-1`, 20x20 all-`-1` grid (proves `std::optional` avoids `-1` sentinel TLE), alternating `-1` sums, 50 random signed grids (`memo == 2D`) | PASS |
| 5 | `max_subarray_sum` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty -> `0`, single negative `[-5]`, all-negative `[-8,-3,-6,-2,-5] -> -2`, mixed classic case -> `6`, 64-bit `4e9` sum | PASS |
| 6 | `max_profit_cooldown` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, 1-day, strictly decreasing -> `0`, `[1,2,3,0,2] -> 3`, 50 random arrays ($N \le 9$) vs exact $O(3^N)$ brute-force recursion | PASS |
| 7 | `lcs_length`, `get_lcs` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty strings, `"abcde"/"ace"`, `"AGGTAB"/"GXTXAYB"` (verified `get_lcs` is a valid subsequence of both strings with length `== lcs_length`) | PASS |
| 8 | `edit_distance` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty strings, pure insert/delete, `"cat" -> "cute"` (`2`), `"kitten" -> "sitting"` (`3`) | PASS |
| 9 | `lis_length_quadratic`, `lis_patience`, `lis_reconstruct` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, all-equal `[5,5,5]`, strictly decreasing, negatives, 200 random stress tests ($N \le 30$) verifying `quadratic == patience == reconstruct.size()` and strict monotonicity | PASS |
| 10 | `knapsack_01` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Negative capacity, `capacity == 0` with `wt == 0` items (`+5`, `-3`), mismatched sizes, 64-bit `4e9` value sum, 50 random brute-force checks ($N \le 10$) including `wt == 0` items | PASS |
| 11 | `can_reach_sum` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `target < 0` (`false`), `target == 0` (`true`), empty input, zero entries skipped, reachable & unreachable targets (`std::vector<std::uint8_t>`) | PASS |
| 12 | `matrix_chain` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `dims.size() < 2`, 1 matrix (`0`), `{10,30,5,60} -> 4500`, large `{50000,50000,50000} -> 125'000'000'000'000` (zero 32-bit multiplication UB) | PASS |
| 13 | `weighted_interval_scheduling` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, touching endpoints `[0,5]` + `[5,10]` compatible, negative weight skipped, 100 random stress tests ($N \le 11$) vs exact $2^N$ subset search | PASS |
| 14 | `shortest_tsp_tour` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `n = 0, 1` (`0`), `n = 21` guard (`INF`), 3-node closed tour (`45`) vs missing return edge (`INF`), 50 random sparse directed graphs ($2 \le N \le 6$) vs exact $(N-1)!$ brute force | PASS |
| 15 | `min_partition_sessions` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty (`0`), `n = 16` / negative capacity / oversized task (`std::nullopt`), zero-duration tasks, 80 random stress tests ($N \le 7$) vs exact branch-and-bound bin packing | PASS |
| 16 | `tree_max_independent_set` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | Empty, 1-node negative (`0`) & positive, 100 random trees ($N \le 12$, signed weights) vs exact $2^N$ independent-set brute force | PASS |
| 17 | `count_coin_ways` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `amount < 0` (`0`), `amount == 0` (`1`), non-positive coins skipped, `{1,2,5}` -> `4`, coins `1..50` for `amount = 200` matching exact Python big-int `% 1'000'000'007` (`146963578`) | PASS |
| 18 | `get_min_coins` | `-std=c++23 -Wall -Wextra -Werror` (`0` warnings) | `amount < 0` (`std::nullopt`), `amount == 0` (engaged empty vector), unreachable (`std::nullopt`), `{1,3,4}` for `6` (2 coins), `{1,5,6}` for `10` (2 coins) | PASS |

---

## Hygiene & Cleanliness Verification
- Zero `using namespace std;` across all 18 listings.
- Explicit `#include` headers on every standalone `lstlisting` (18/18 ready for `verify_learning_materials.py --cpp`).
- Pure ASCII inside all code blocks and comments; zero platform names, absolute paths, or interactivity wording.
- External temporary harness directory deleted completely after verification; `learning_materials/` untouched.
