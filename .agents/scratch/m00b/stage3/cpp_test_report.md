# Stage 3A C++23 Verification & Runtime Test Report — Module 00B (`m00b`, Deliverable E5.1)

- **Output Artifact:** `.agents/scratch/m00b/stage3/sec5_code.tex`
- **Compiler:** `g++ (GCC) 16.2.1 20260810`
- **Standalone Check Flags:** `-std=c++23 -fsyntax-only -Wall -Wextra -Werror -Wconversion`
- **Runtime Sanitizer Flags:** `-std=c++23 -Wall -Wextra -Werror -Wconversion -fsanitize=address,undefined -fno-omit-frame-pointer`
- **Result Summary:** **11 / 11 standalone listings PASSED** (0 errors, 0 warnings); **ASan/UBSan runtime suite PASSED** (`ALL_RUNTIME_TESTS_PASSED`, exit code 0).

---

## 1. Hygiene & Extraction Checks

- **Extraction Parity:** All 11 `lstlisting` blocks matched cleanly using `learning_materials/verify_learning_materials.py`'s exact regex (`\begin{lstlisting}(?:\[[^\]]*\])?\n(.*?)\end{lstlisting}`), confirming zero nested `]` inside `[caption={...}, label={...}]`.
- **Character & Style Hygiene:** Pure 7-bit ASCII (0 non-ASCII characters), zero `using namespace std;`, zero `(void)x;` boilerplate (every demo function returns a meaningful computed value), zero platform names, zero interactivity wording, zero absolute paths, and every code line $\le 81$ columns (within the $\le 86$ character wrap budget).
- **Minimal Exact `#include` Audit:** Every `#include` header across all 11 listings was manually verified to correspond to a directly referenced ISO C++23 symbol (including `<tuple>` in Listing 6 for `std::get<1>`, `<unordered_map>` in Listing 11, and zero unused `<cstddef>` or `<iostream>` in Listings 3 and 6).

---

## 2. Standalone Compilation Matrix (11 / 11 Passed)

| # | Placement | Label | Lines | Max Col | Errors | Warnings |
|---|-----------|-------|------:|--------:|-------:|---------:|
| 1 | Sec. 1.3 | `lst:m00b_pq_comparators` | 60 | 81 | 0 | 0 |
| 2 | Sec. 2 | `lst:m00b_ranges_folds` | 28 | 80 | 0 | 0 |
| 3 | Sec. 2.1 | `lst:m00b_coord_erase` | 27 | 77 | 0 | 0 |
| 4 | Sec. 3.1 | `lst:m00b_numeric_midpoint` | 44 | 79 | 0 | 0 |
| 5 | Sec. 3.2 | `lst:m00b_bit_bitset_ssize` | 58 | 75 | 0 | 0 |
| 6 | Sec. 4 | `lst:m00b_views_cookbook` | 56 | 76 | 0 | 0 |
| 7 | Sec. 5 | `lst:m00b_string_view_format` | 10 | 73 | 0 | 0 |
| 8 | Sec. 6 | `lst:m00b_span_mdspan` | 40 | 77 | 0 | 0 |
| 9 | Sec. 6 | `lst:m00b_optional_expected_raii` | 52 | 79 | 0 | 0 |
| 10 | Sec. 7.1 | `lst:m00b_concepts_deducing_this` | 42 | 81 | 0 | 0 |
| 11 | Sec. 7.2 | `lst:m00b_fast_io_splitmix` | 51 | 79 | 0 | 0 |

---

## 3. Live ASan / UBSan Runtime Unit Test Matrix

All 11 verbatim extracted listings were compiled into one instrumented binary (`-fsanitize=address,undefined`) and executed with zero sanitizer diagnostics:

| Listing | Verified Edge Cases & Assertions | Status |
|---------|----------------------------------|--------|
| `lst:m00b_pq_comparators` | `pq_comparator_demo()` returns `{7, Task{5, 10}, 1}`; `WorseTask` irreflexivity on `(5,5)` and overflow-free comparison of `INT_MIN` vs. `INT_MAX`; heterogeneous `lookup_score` hit (`95`) and miss (`-1`) with `std::string_view`. | PASS |
| `lst:m00b_ranges_folds` | `summarize_players({{"Alice", 50}, {"Bob", 80}, {"Charlie", 40}})` returns `{"Bob", 170}` (fold runs pre-sort matching `0 -> 50 -> 130 -> 170` trace); empty input returns `{"", 0}`; three `2'000'000'000` scores sum cleanly to `6'000'000'000LL` (zero 32-bit overflow). | PASS |
| `lst:m00b_coord_erase` | `compress_coordinates({100, -5, 100, 42}) == {2, 0, 2, 1}`, empty `{}` -> `{}`, all-equal `{7, 7, 7}` -> `{0, 0, 0}`, strictly sorted `{-10, 0, 10}` -> `{0, 1, 2}`; `modern_erase_demo() == {3, 5}`. | PASS |
| `lst:m00b_numeric_midpoint` | `midpoint(-5e18, 5e18) == 0`, `midpoint(1, 2) == 1`, `midpoint(2, 1) == 2`, `midpoint(-2, -1) == -2`, `midpoint(-1, -2) == -1`; `relax_min(INF, INF, INF, 1e9) == INF` (zero signed overflow); `safe_mod(-1, 7) == 6`, `safe_mod(-14, 7) == 0`, `safe_mod(INT64_MIN, 7) == 6`, `safe_mod(-1, INT64_MAX) == INT64_MAX - 1`; `parse_int_view` accepts `"42"`, `"-9000000000000"` and rejects `""`, `"12abc"`, and 24-digit overflow. | PASS |
| `lst:m00b_bit_bitset_ssize` | `constexpr` `static_assert` on `bit_ops_demo()` (`ones=2`, `tz=3`, `zero_width=0`, `ceil13=16U`, `lowbit=4`); `sum_adjacent_diffs` safe on `{}`, `{42}`, `{10, 25, 20}` (`10`) via signed `std::ptrdiff_t` + `std::ssize`; `reverse_copy_unsigned` safe on `{}` and `{10, 20, 30}`; `can_make_subset_sum` on `{3, 7, 11}` (`0, 10, 18, 21` true; `5` false; oversized weight `300` and `target == 256` handled cleanly). | PASS |
| `lst:m00b_views_cookbook` | `sum_first_five_even_squares() == 220`; `views_cookbook_demo({-2, 5, 10, -1, 4})` yields `positive_indexed={{1,5}, {2,10}, {4,4}}`, `adjacent_diffs={7, 5, -11, 5}`, `triple_sums={13, 14, 13}`; safe on `{}` and 2-element `{1, 2}`. | PASS |
| `lst:m00b_string_view_format` | `format_trimmed_tag("  hi  ") == "[hi] (len=02)"`, `""` -> `"[] (len=00)"`, `"    "` -> `"[] (len=00)"`, `"abc"` -> `"[abc] (len=03)"`. | PASS |
| `lst:m00b_span_mdspan` | `compute_sum({INT_MAX, INT_MAX, INT_MAX}) == 3LL * INT_MAX` (no 32-bit overflow); empty span -> `0`; `span_subslice_demo() == {10, 18, 27, 3}`; `flat_grid_mdspan_demo(3, 4) == 78`, `(1, 1) == 1`, `(0, 4) == 0`. | PASS |
| `lst:m00b_optional_expected_raii` | `raii_optional_expected_demo() == {true, 14}`; `is_valid_bst` accepts valid tree containing `INT64_MIN` and `INT64_MAX`, rejects duplicate `INT64_MIN` and ancestor-bound violation, accepts `nullptr`; `safe_divide` verifies ok path (`42 / 6 == 7`), `"division by zero"`, `"signed overflow"` (`INT64_MIN / -1`), and `.transform().value_or()`. | PASS |
| `lst:m00b_concepts_deducing_this` | `constexpr` `static_assert` on `lowest_set_bit` across `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t` (including `0`, `12`, MSB powers of 2); `first_true` on `[-5e18, 5e18]` (target `0`, target `-12345`, all-false -> `hi`, all-true -> `lo`, empty `[5, 5)`); `count_reachable_dfs` on cyclic + self-loop + disconnected graph (`3`, `2`), empty graph (`0`), and out-of-range start (`0`). | PASS |
| `lst:m00b_fast_io_splitmix` | `pair_hash_demo() == 141`; `PairHash` produces distinct hashes for `{1, 2}`, `{2, 1}`, and `{5, 5}` with `PairHash{}({5, 5}) != 0`; `unordered_map` round-trip verified for all three pairs and 1,000 sequential `uint64_t` keys with `SplitMix64`. | PASS |

---

## 4. Prose-to-Code Parity Notes for Stage 3B (`prose-writer`)

1. **`lst:m00b_ranges_folds`:** `fold_left` is called *before* `ranges::sort` so the narrative accumulator trace on `{"Alice", 50}, {"Bob", 80}, {"Charlie", 40}` matches `0 -> 50 -> 130 -> 170` verbatim.
2. **`lst:m00b_numeric_midpoint`:** `safe_mod(x, mod)` uses `const std::int64_t r = x % mod; return r < 0 ? r + mod : r;` (algebraically identical to `((x % mod) + mod) % mod` for `mod <= INT64_MAX / 2`, while remaining overflow-free all the way to `mod == INT64_MAX`).
3. **`lst:m00b_bit_bitset_ssize`:** `sum_adjacent_diffs` explicitly pairs signed `std::ptrdiff_t i` with `std::ssize(vals) - 1` (never `std::size_t i`) to uphold `[B4]`.
4. **Repository Cleanliness:** Zero files inside `learning_materials/` were created or modified.
