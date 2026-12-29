# Stage 3A C++23 Engineer Test Report -- Module 16 (`m16`)

- **Date:** 2026-12-29
- **Output Artifact:** `.agents/scratch/m16/stage3/sec5_code.tex`
- **Compiler:** `g++ 13.3.0` (`Ubuntu 24.04`)
- **Standalone Compile Flags:** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Werror` (also verified with `-Wshadow`)
- **Runtime Test Flags:** `g++ -std=c++23 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined`
- **Warnings / Errors:** `0` warnings, `0` errors across all 9 standalone compiles and runtime harness
- **Hygiene Checks:** 100% ASCII, zero `using namespace std;`, zero square brackets inside `lstlisting` options (100% compatible with `verify_learning_materials.py`'s `extract_listings` regex), global max code line length `82 <= 84`, `learning_materials/` untouched, `/tmp/lm_m16_cpp/` deleted.

---

## 1. Listing Summary & Standalone Verification

| # | Label | Primary Types / Functions | Lines | Max Col | Standalone Compile | Runtime + Stress |
|---|---|---|---|---|---|---|
| 5.1 | `lst:m16_fenwick` | `FenwickTree`, `Fenwick2D` | 121 | 82 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.2 | `lst:m16_two_bit` | `RangeAddFenwick` | 83 | 78 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.3 | `lst:m16_coord_compress` | `Query`, `IndexBit`, `compress_coordinates`, `rank_1based`, `count_inversions`, `offline_distinct_queries` | 105 | 79 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.4 | `lst:m16_iter_segtree` | `IterativeSegTree<T, Merge>`, `MaxSubNode`, `make_min_segtree`, `make_max_subarray_segtree` | 117 | 79 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.5 | `lst:m16_segtree_walk` | `RangeMaxWalkSegTree` | 101 | 80 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.6 | `lst:m16_lazy_add_sum` | `LazyAddSumSegTree` | 97 | 76 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.7 | `lst:m16_lazy_assign_min` | `LazyAssignMinSegTree` | 103 | 80 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.8 | `lst:m16_lazy_affine_sum` | `LazyAffineSumSegTree` | 132 | 79 | PASS (0 warn) | PASS (ASan/UBSan) |
| 5.9 | `lst:m16_implicit_segtree` | `ImplicitSegTree` | 93 | 80 | PASS (0 warn) | PASS (ASan/UBSan) |

---

## 2. Key Engineering Fixes & Standardization Applied

- **`[B4]` Infinite-loop & `SIZE_MAX` wrap fix:**
  - `FenwickTree::add` guards `if (idx0 >= n_) return;`.
  - `FenwickTree::prefix_sum`, `Fenwick2D::prefix_sum`, and `RangeAddFenwick::prefix_sum` clamp via `(idx0 >= n_) ? n_ : idx0 + 1` before incrementing, eliminating `SIZE_MAX + 1 == 0` wraparound.
- **`[B5]` Explicit `pull(v)` architecture:**
  - Extracted explicit `pull(v)` invoked in `build` and `update` across all 5 recursive/lazy/implicit Segment Trees (`RangeMaxWalkSegTree`, `LazyAddSumSegTree`, `LazyAssignMinSegTree`, `LazyAffineSumSegTree`, `ImplicitSegTree`), matching the 3-verb (`apply`/`push`/`pull`) prose model.
- **Standardized constructors & queries:**
  - `(std::size_t n)` + `(std::span<const ...>)` constructors and `size() const noexcept` across `FenwickTree`, `RangeAddFenwick` (including $O(N)$ difference build), `IterativeSegTree`, `RangeMaxWalkSegTree`, `LazyAddSumSegTree`, `LazyAssignMinSegTree`, and `LazyAffineSumSegTree`.
  - `rows()` / `cols()` on `Fenwick2D`; `max_coord()` / `node_count()` on `ImplicitSegTree`.
  - Explicit `// non-const: query() calls push()` annotations on lazy queries.
- **C++23 Concepts & Sentinel Safety:**
  - `IterativeSegTree` constrains `Merge` with `std::regular_invocable<const Merge&, const T&, const T&>` and `std::convertible_to<std::invoke_result_t<const Merge&, const T&, const T&>, T>` (verified by `static_assert` rejecting a mutable-only functor).
  - Safe sentinels `kInf = max() / 2` and `kNegInf = lowest() / 2` throughout; `MaxSubNode` uses `bool empty = true` to avoid `INT64_MIN` addition UB; `LazyAssignMinSegTree` uses `std::optional<std::int64_t>` tags; `LazyAffineSumSegTree` safely normalizes negative inputs (including `INT64_MIN`) and guarantees overflow-free `int64_t` modular arithmetic for `1 <= mod <= 3'000'000'000`.
  - `ImplicitSegTree` captures child node indices in local `std::uint32_t` variables before calling `new_node()` / recursing, preventing dangling references across `std::vector` reallocation.

---

## 3. Runtime & Randomized Stress Test Coverage

All tests compiled and ran cleanly under `-std=c++23 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined`:

1. **`FenwickTree` + `Fenwick2D` (`lst:m16_fenwick`):**
   - Fixed sizes `n = 0, 1, 2, 6, 9, 10`, both constructors, `idx0 = SIZE_MAX` on `add` and `prefix_sum`, `l > r`, `r >= n`, `r = SIZE_MAX`.
   - `lower_bound`: `K <= 0` (`0`, `-10`, `INT64_MIN`), `K > total`, all-zero array `[0, 0, 0, 0]`, zero-weight gaps `[2, 0, 0, 3, 0, 1]`, multiset `{1, 1, 3, 3, 3}` (`[2, 0, 3]`).
   - Randomized stress: 200 trials x 200 ops (sizes `0..40`, signed & non-negative) vs. brute-force.
   - `Fenwick2D`: `0x0`, `0x5`, `5x0`, `1x1`, `SIZE_MAX` bounds, inverted rects, plus 50 random grids x 200 ops vs. brute-force.
2. **`RangeAddFenwick` (`lst:m16_two_bit`):**
   - Fixed sizes `0, 1, 2, 6, 9, 10`, $O(N)$ span initialization (with negatives), `SIZE_MAX` / `l > r` / `r >= n`.
   - Explicit $p = 5$ and $p = 6$ boundary check testing the $-\delta r$ term.
   - Randomized stress: 200 trials x 200 ops (both zero-init and random span init) vs. brute-force.
3. **Coordinate Compression, Inversions & Offline Sweep (`lst:m16_coord_compress`):**
   - Empty input, `INT64_MIN`/`INT64_MAX`, all-equal, mixed duplicates (`[5, 5, 2] -> 2`, `[3, 1, 3, 2, 1] -> 6`), plus 300 random arrays (sizes `0..50`) vs. $O(N^2)$ brute-force.
   - `offline_distinct_queries`: empty array, `l > r`, `l >= n`, `r = SIZE_MAX`, exact $N = 6$ trace `[4, 2, 4, 3, 2, 4]`, plus 150 random trials x up to 100 queries vs. `std::set`.
4. **`IterativeSegTree` + `MaxSubNode` (`lst:m16_iter_segtree`):**
   - Compile-time `static_assert` rejecting non-`const` `Merge`.
   - Non-commutative string concatenation on EVERY $N = 0 \dots 20$, verifying ALL pairs `(l, r)` including `(0, N)` before and after point updates (confirms wrap-split `tree_[1]` is never read directly).
   - `MaxSubNode`: empty range (`empty == true`), all-negative `[-5, -2, -8] -> best == -2`, Seam-Closure diagram check `L = [2, -1]`, `R = [3, -4] -> best == 4`, plus 150 random trials x 150 ops vs. $O(N^2)$ Kadane brute-force.
5. **`RangeMaxWalkSegTree` (`lst:m16_segtree_walk`):**
   - Fixed sizes `0, 1, 2, 6, 9, 10`, `SIZE_MAX` / `ql > qr` / `qr >= n`.
   - Diagram trace check on `A = [9, 3, 2, 7, 4, 8]` (`find_first(1, 5, 6) == 3`, point update `set(3, 1)` -> `find_first(1, 5, 6) == 5`).
   - Randomized stress: 200 trials x 250 ops (`set`, `range_max`, `find_first`) vs. linear scan.
6. **`LazyAddSumSegTree` (`lst:m16_lazy_add_sum`):**
   - Fixed sizes `0, 1, 2, 6, 9, 10`, bounds guards, plus 200 random trials x 250 ops vs. brute-force.
7. **`LazyAssignMinSegTree` (`lst:m16_lazy_assign_min`):**
   - Fixed sizes `0, 1, 2, 6, 9, 10`, bounds guards, `kInf = max() / 2`.
   - Explicit range-assign `0` followed by partial overwrite forcing `0`-tag pushdown.
   - Randomized stress: 200 trials x 250 ops (25% `val == 0` bias) vs. brute-force.
8. **`LazyAffineSumSegTree` (`lst:m16_lazy_affine_sum`):**
   - Fixed sizes `0, 1, 2, 6, 9, 10`, bounds guards.
   - Stacked colliding tags without intermediate queries (positive/negative `a` and `b`, `a = 0` range assign, `a = 1, b = 0` identity, `INT64_MIN` offset) at `M = 1'000'000'007`.
   - Randomized stress: 200 trials x 250 ops across `M in {1'000'000'007, 998'244'353, 13, 1}` vs. `__int128` reference.
9. **`ImplicitSegTree` (`lst:m16_implicit_segtree`):**
   - `max_coord` edge cases: `-1`, `0`, `1'000'000'000`, `1'000'000'000'000'000'000LL` ($10^{18}$).
   - Coordinates near `0` (`0, 1`) and `10^9` (`10^9 - 1, 10^9`), out-of-range coordinates, `ql > qr`, verifying `const range_sum` allocates `0` nodes.
   - Randomized stress with `reserve_nodes = 0` (forcing repeated vector reallocations under ASan/UBSan): 5,000 mixed sparse updates & queries over `[0, 10^9]` vs. `std::map` (`35,451` pool nodes allocated).
