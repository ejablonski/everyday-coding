# Stage-3A C++23 Verification & Runtime Test Report — `m13`

- **Source Deliverable:** `.agents/scratch/m13/stage3/sec5_code.tex` (5 standalone `lstlisting` blocks, 18 functions + `CycleInfo`)
- **Toolchain:** `g++` (GCC 16.2.1), C++23
- **Standalone Syntax & Warning Flags:** `g++ -std=c++23 -Wall -Wextra -Werror -Wpedantic -fsyntax-only` (also verified clean under `-Wshadow -Wconversion -Wsign-conversion`) — **0 errors, 0 warnings**
- **Runtime Sanitizer Flags:** `g++ -std=c++23 -Wall -Wextra -Werror -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer -O1` — **0 ASan/UBSan diagnostics**
- **Hygiene Checks:** Strictly ASCII-only (`0` non-ASCII characters), zero `using namespace std;`, zero platform mentions, zero non-portable extensions (`__int128` absent from all listings), explicit `#include` headers in every listing.

## Per-Listing & Per-Function Verification Matrix

| Listing | Function / Type | Flags & Warnings | Edge Cases Verified (ASan + UBSan) | Differential Fuzz Count | Status |
|---|---|---|---|---:|---|
| 5.1 | `three_sum_zero` | `-std=c++23 -Wall -Wextra -Werror -Wpedantic` (`0` warnings) | Empty, 1–2 elements, `[0,0,0,0,0]`, `[INT_MIN, 1, INT_MAX]`, `[INT_MIN, INT_MIN, INT_MAX]`, `[INT_MAX, INT_MAX, INT_MAX]`, `[INT_MIN, INT_MIN, INT_MIN]` | 2,000 | **PASS** |
| 5.1 | `max_water_area` | Same (`0` warnings) | Empty, 1 element, `[1,8,6,2,5,4,8,3,7] -> 49`, `[1,8,2,3] -> 6`, `[INT_MAX, 0, INT_MAX]` (64-bit product) | 3,000 | **PASS** |
| 5.1 | `trap_rain_water` | Same (`0` warnings) | Empty, 1–2 elements, flat, strictly monotonic, `[0,1,0,2,1,0,1,3,2,1,2,1] -> 6`, `[4,2,0,3,2,5] -> 9`, `[3,0,2,0,4] -> 7`, `$10^9$` / `INT_MAX` heights (64-bit safe) | 3,000 | **PASS** |
| 5.2 | `deduplicate_at_most_k` | Same (`0` warnings) | Empty, `k = 0`, `k = SIZE_MAX`, `[1,1,1,2,2,3]` (`k = 2 -> 5`), all equal | 3,000 | **PASS** |
| 5.2 | `dutch_national_flag` | Same (`0` warnings) | Empty, `[2]`, `[2,2,2]`, `[2,2,2,2,2]` (zero `std::size_t` underflow via half-open `high`), all `0`s, all `1`s, `[2,0,2,1,1,0]`, `pivot = INT_MIN` / `INT_MAX` | 3,000 | **PASS** |
| 5.2 | `CycleInfo` + `find_cycle_info` | Same (`0` warnings) | Empty, `start >= n`, self-loop at start (`mu = 0, lambda = 1`), pure cycle (`mu = 0, lambda = 3`), tail + self-loop (`mu = 2, lambda = 1`), rho graph (`mu = 2, lambda = 4`), acyclic path | 3,000 | **PASS** |
| 5.2 | `advance_k_steps` | Same (`0` warnings) | Empty, `start >= n`, `k = 0`, `k < mu`, `k == mu`, `k = 10^18`, `k = UINT64_MAX`, acyclic termination with `k = 10^18` | 21,000 | **PASS** |
| 5.2 | `intersect_sorted_intervals` | Same (`0` warnings) | Empty input, touching point overlaps `[5,5]`, `[INT64_MIN, INT64_MAX]` covering multiple sub-intervals | 3,000 | **PASS** |
| 5.2 | `is_subsequence` | Same (`0` warnings) | Both empty, empty needle, empty haystack, positive match, reversed order | 3,000 | **PASS** |
| 5.3 | `max_sum_window_k` | Same (`0` warnings) | Empty, `k = 0`, `k > N`, all-negative array `[-5,-2,-8,-1]`, `3 * INT_MAX` and `2 * INT_MIN` 64-bit sums | 3,000 | **PASS** |
| 5.3 | `find_anagram_starts` | Same (`0` warnings) | Empty text/pattern, `M > N`, uppercase/digits/punctuation, negative `char` bytes (`0x80`, `0xFF`), embedded `'\0'` bytes (`std::array<std::ptrdiff_t, 256>`) | 3,000 | **PASS** |
| 5.4 | `longest_with_at_most_k_zeros` | Same (`0` warnings) | Empty, `k = 0` on `[0,0,0]` (zero `size_t` wrap via `right + 1 - left`), `k = 0` on mixed bits, `k = SIZE_MAX` | 3,000 | **PASS** |
| 5.4 | `longest_unique_substring` | Same (`0` warnings) | Empty, all equal `"aaaa"`, backward-jump trap `"abba" -> 2`, negative `char` + NUL bytes | 3,000 | **PASS** |
| 5.4 | `min_subarray_len_at_least` | Same (`0` warnings) | Empty, `target <= 0`, unreachable target, `[2,3,1,2,4,3]` (`7 -> 2`), `[1,0,4,2,1,5,1]` (`6 -> 2`), `2 * INT_MAX` 64-bit sum | 3,000 | **PASS** |
| 5.4 | `count_subarrays_product_less_than` | Same (`0` warnings) | Empty, `limit <= 1` (`INT64_MIN, 0, 1`), all `1`s, single elements `>= limit`, `[10,5,2,6]` (`100 -> 8`), huge `INT_MAX` elements with `limit` up to `INT64_MAX` (overflow-free `prod > (limit - 1) / x`) | 4,000 C++ + 3,000 Python | **PASS** |
| 5.5 | `min_window_substring` | Same (`0` warnings) | Empty `s`/`t`, `M > N`, `"ADOBECODEBANC"/"ABC" -> "BANC"`, `"ABBC"/"ABC" -> "ABBC"`, no match, negative `char` + NUL bytes (`std::array<std::ptrdiff_t, 256>`) | 3,000 | **PASS** |
| 5.5 | `count_at_most_k_distinct` | Same (`0` warnings) | Empty, `k = 0`, `k = SIZE_MAX` (wrap-safe `reserve`), `k > N`, `[1,2,1,2,3]` (`k = 2 -> 12`) | 3,000 | **PASS** |
| 5.5 | `count_exact_k_distinct` | Same (`0` warnings) | Empty, `k = 0`, `k = SIZE_MAX`, `[1,2,1,2,3]` (`k = 2 -> 7`) | 3,000 | **PASS** |

## Notes for `prose-writer` (Prose-to-Code Parity)

1. **`count_subarrays_product_less_than` Overflow Guard:** Uses `prod > (limit - 1) / x` (strictly equivalent to `prod * x >= limit` for `limit >= 2` and `1 <= x < limit`) rather than `(limit + x - 1) / x`, because `limit + x - 1` itself overflows `std::int64_t` when `limit == INT64_MAX` and `x >= 2`. Verified against 4,000 C++ 128-bit oracle cases and 3,000 Python arbitrary-precision cases up to `INT64_MAX` / `INT_MAX`.
2. **Empty-Window Length Safety:** Variable-window length expressions use `right + 1 - left` so empty shrunk windows (`left == right + 1`, e.g., `k == 0` in `longest_with_at_most_k_zeros`) never wrap unsigned `std::size_t`.
3. **Temporary Test Artifacts:** `/tmp/m13_cpp_test` deleted after all checks passed; `learning_materials/` was never modified.
