# Stage 3A C++23 Compile & Runtime Test Report — Module 05 (`m05`)

- **Source File:** `.agents/scratch/m05/stage3/sec5_code.tex`
- **Total Standalone `lstlisting` Blocks:** 14 (covering Worklist Items 1–10)
- **Standalone Syntax Check:** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Werror` (0 warnings, 0 errors across all 14 blocks)
- **Runtime Test Flags:** `g++ -std=c++23 -O1 -Wall -Wextra -Werror -fsanitize=undefined,address` (0 warnings, 0 sanitizer faults, 14/14 PASS)

| # | Listing / Functions | Standalone Warnings | Runtime Edge Cases & Cross-Checks Tested | Status |
|---|---|---:|---|---|
| 1 | `factorial`, `factorial_tail` | 0 | `static_assert` on `-1, 0, 1, 5, 20, 21`; runtime `INT_MIN`, `INT_MAX`, and parity loop `n = -5..25` | **PASS** |
| 2 | `generate_parenthesis` | 0 | `n = -100, -1` (`{}`), `n = 0` (`{""}`), `n = 1, 2` exact output, `n = 0..7` Catalan counts $C_0 \dots C_7$, uniqueness & balance check | **PASS** |
| 3a | `subsets` | 0 | Empty `{}` (`{{}}`), single `{42}`, exact preorder on `[1, 2]` (`[], [1], [1,2], [2]`), negatives & $n = 5$ ($32$ unique) | **PASS** |
| 3b | `subsets_with_dup` | 0 | Empty `{}`, single `{7}`, unsorted `[2, 1, 2]` (caller untouched, exact 6-subset visit order), all-equal `{5,5,5,5}`, bitmask brute-force cross-check with negatives & multi-group duplicates | **PASS** |
| 4a | `permutations` | 0 | Empty `{}` (`{{}}`), single `{-5}`, exact 6-element order on `[1, 2, 3]`, $n = 5$ ($120$ unique) with negatives | **PASS** |
| 4b | `unique_permutations` | 0 | Empty `{}`, single `{9}`, all-equal `{4,4,4,4}`, `[2, 1, 1]` exact visit order, `std::ranges::next_permutation` reference cross-check on 3 multi-duplicate/negative cases | **PASS** |
| 4c | `unique_permutations_iter` | 0 | Empty `{}`, single `{3}`, all-equal `{2,2,2}`, `[2, 1, 1]` exact lexicographic order, `{-3, 0, -3, 5}` ($12$ unique) | **PASS** |
| 5 | `combinations` | 0 | Negatives (`n < 0`, `k < 0`), `k > n`, `(0, 0)`, `(3, 0)`, `(INT_MAX, 0)`, `(1, 1)`, `(4, 2)` exact order, `(6, 3)` ($20$), `(4, 4)`, direct `INT_MAX` tail (`[INT_MAX-1, INT_MAX]` & `[INT_MAX]`) under UBSan (zero signed overflow on `i + 1` and `++i`) | **PASS** |
| 6a | `combination_sum` | 0 | Negative target, zero/negative candidates guard, empty candidates (`target = 0` vs `5`), unsatisfiable target, unsorted duplicate candidates `{7, 3, 2, 6, 3}` for `7`, `{2, 3, 5}` for `8`, `{1, 2, 3}` for `5` uniqueness & sum check | **PASS** |
| 6b | `can_partition_k_buckets` | 0 | Empty input, `k <= 0`, `k > n`, non-positive element guard, `k = 1`, satisfiable & unsatisfiable cases, `INT_MAX` 64-bit sum overflow safety, brute-force cross-check on small inputs + `n = 16, k = 6` fast termination | **PASS** |
| 7 | `palindrome_partitions` | 0 | `static_assert` on `is_palindrome` (`""`, `"a"`, `"abba"`, `"ab"`), `""` (`{{}}`), `"a"`, `"aab"` exact partitions, `"aaaa"` ($2^3 = 8$), `"abc"` | **PASS** |
| 8 | `word_exists` | 0 | Empty board with `""` and `"A"`, `1 x 1` cell reuse prevention (`"Z"` vs `"ZZ"`), multi-row grid `"ABCCED"`, `"SEE"`, `"ABCB"`, `"ABCCEDX"`, board immutability asserted after every call (including early-exit `true`) | **PASS** |
| 9 | `min_assignment_cost` | 0 | Empty `{}`, `1 x 1` positive & negative, `3 x 3` example (`9`), negative-entry matrix, 100 randomized `n = 2..6` matrices cross-checked against `std::ranges::next_permutation` brute force | **PASS** |
| 10 | `solve_n_queens` | 0 | `n = -5, 0` (`{}` — zero `2 * sz - 1` underflow), `n = 1..8` exact solution counts (`1, 0, 0, 2, 10, 4, 40, 92`), full non-attacking board verification, exact `n = 4` board layouts; confirmed 1D `queen_col` $O(n)$ auxiliary working space (`[B3]`) | **PASS** |
