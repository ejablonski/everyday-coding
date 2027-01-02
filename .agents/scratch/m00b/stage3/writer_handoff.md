# Stage 3B Writer Handoff — Module 00B (`m00b`, Deliverable E5.1)

- **Target File Rewritten:** `learning_materials/00.cpp_reference.tex`
- **Date:** 2027-01-02
- **Verbatim Stage-3A Parity:**
  - All **11 `lstlisting` blocks** from `.agents/scratch/m00b/stage3/sec5_code.tex` (`lst:m00b_pq_comparators` through `lst:m00b_fast_io_splitmix`) embedded **byte-for-byte verbatim** and cited via `Listing~\ref{lst:m00b_...}`.
  - All **5 `figure` blocks** from `.agents/scratch/m00b/stage3/diagrams.tex` (`fig:m00b_vector_reallocation`, `fig:m00b_lazy_pipeline`, `fig:m00b_view_lifetime`, `fig:m00b_memory_layout`, `fig:m00b_flat_vs_jagged`) embedded **byte-for-byte verbatim** and cited via `Figure~\ref{fig:m00b_...}` in adjacent prose.
- **Automated Static Pre-Flight Verified (no `pdflatex` run per Stage-3B scope):**
  - 0 non-ASCII characters; 0 raw Markdown (`**`, backticks); 0 interactivity words; 0 platform names; 0 unescaped `_`/`%`/`&`/`^`/`~` inside `\texttt` or tables; 0 unlinked `Module XX` references outside Version History; `\usepackage{hyperref}` loaded last after `tikz`/`\usetikzlibrary`; `learning_materials/` clean (no build artifacts).

---

## 1. Clean-Slate Rewritten Sections (Rule 5)
Preserved the canonical visual shell, 8-section meta-reference architecture + Solutions + Version History, `booktabs` tables, verified figures, and all immutable historical Version History rows (removing only the accidental verbatim duplicate `2026-11-29` row). Rewrote completely fresh from a whiteboard in airy 4--5 rendered PDF line paragraphs:
- **Front Matter:** Title Banner (`MODULE 00B | MODERN C++23 QUICK REFERENCE`, `Modern C++23 Quick Reference`), `overviewbox`, canonical TOC spacing, `\markboth{Before You Start}{}` + `prereqbox`.
- **Sections 1.1, 1.2, 1.3** (Containers, Cache Locality, Associative Traps, Priority Queue Polarity & Strict Weak Ordering).
- **Sections 2, 2.1** (`std::ranges`, Projections, Sorting/Selection Triage, Coordinate Compression Trace & Uniform Erasure).
- **Sections 3.1, 3.2** (Numeric Helpers, `std::midpoint`, `INF = max()/4`, Systems Helpers, `<bit>`, `std::bitset<M>`, Safe `std::ssize` / Countdown / Lowbit).
- **Section 4** (Pull-Based `std::views` Trace, P2415R2 Ownership, `views::filter` Pitfalls, C++23 Views Cookbook).
- **Section 5** ($O(N^2)$ String Traps, SSO, `std::string_view` Lifetime/Null-Terminator Rules, `std::format`/`std::println`).
- **Sections 6.1, 6.2, 6.3** (Stack vs. Heap, `std::span`, Flat 1D Buffer + C++23 `std::mdspan`, Ownership Ladder, RAII, `optional`/`expected`/`variant`).
- **Sections 7.1, 7.2** (Structured Bindings, C++23 Deducing `this` Origin Story, `std::move`/Value Categories/NRVO, `<concepts>`, Fast I/O Preconditions, Randomized `SplitMix64` + `PairHash`).
- **Section 8 & Solutions** (Cold-Start Playbook, 3 Blank-Editor Decision Walkthroughs, 8 Distributed 6-Mode Drills + Matching Solutions & `\trapnote` Diagnostics).

---

## 2. Revision Brief Checklist Mapping (`[B1]`–`[B8]`, `[M1]`–`[M16]`, `[E1]`–`[E4]`)

### Blockers
- **`[B1]`** Retitled banner (`MODULE 00B \quad|\quad MODERN C++23 QUICK REFERENCE` / `Modern C++23 Quick Reference`) and replaced cheat-sheet cadence with whiteboard bug/performance hooks, worked traces, and 4--5 line paragraphs across all 8 sections.
- **`[B2]`** Fixed `prereqbox` Item 2 to contrast C++23 64-bit `0uz - 1uz` ($2^{64}-1 \approx 1.84 \times 10^{19}$) vs. 32-bit `0u - 1u` ($2^{32}-1 = 4{,}294{,}967{,}295$).
- **`[B3]`** Replaced ill-formed `std::sort(v, std::less<>{})` in Sec. 1.3 with `std::ranges::sort(v, std::less<>{})` (noting classic `std::sort(v.begin(), v.end(), std::less<>{})`).
- **`[B4]`** Documented `std::ptrdiff_t` and usual-arithmetic-conversion trap when mixing `std::size_t i` with `std::ssize(v) - 1`; mandated signed `std::ptrdiff_t i`, `i + 1 < v.size()`, or `std::cmp_less(i, std::ssize(v) - 1)` in Sec. 3.2 prose, Listing 5, Exercise 3(3), and Solution 3(3).
- **`[B5]`** Added dedicated `std::midpoint(a, b)` whiteboard subsection in Sec. 3.1 (showing overflow pairs for both `(lo + hi) / 2` and `lo + (hi - lo) / 2`, plus rounding-toward-first-argument floor/ceil rule and same-array pointer support), embedded Listing 4 & Listing 10 (`first_true` using `std::midpoint`), and drilled it in Exercise 3(1).
- **`[B6]`** Guarded Section 8 Rapid Triage, Section 1.2 Watch Out, Walkthrough B, and Solution 7(1) with `if (auto it = ms.find(x); it != ms.end()) ms.erase(it);`.
- **`[B7]`** Qualified `<bit>` bit-manipulation functions as standard/extended unsigned integer types (excluding `bool`, `char8_t`/`16_t`/`32_t`, signed types; noting `bit_cast` & `byteswap`), documented `bit_width(0u) == 0` returning `int` (LWG 3656, `- 1` negative-shift UB), `bit_floor(0u) == 0`, `bit_ceil(0u) == 1`, `bit_ceil` overflow UB, safe `countl_zero`/`countr_zero(0u)`, and signed `k` for `rotl`/`rotr`. Split kitchen-sink Listing 4 cleanly into Listing 4 (Sec. 3.1), Listing 5 (Sec. 3.2), and Listing 10 (Sec. 7.1, with full Deducing `this` origin story).
- **`[B8]`** Added `\providecommand{\modlink}[2]{#2}`, converted all 37 cross-module links to `\modlink{mXX}{...}`, prefixed and cited all 5 `fig:m00b_*` figures, removed the accidental duplicate `2026-11-29` Version History row, preserved all other historical rows verbatim, and appended one concise print-native `2027-01-02` row.

### Majors
- **`[M1]`** Restored canonical banner/overview/TOC spacing, added `\markboth{Before You Start}{}` before `prereqbox`, added 3-line optimizer-surprise UB example (`bool overflows(int x) { return x + 1 < x; }`), book-vs-bookmark view analogy, and exact vector doubling bound (`< 2N` copies, `< N` copies when $N$ is a power of $2$, `< 3N` total writes; $2\times$ vs. $1.5\times$ MSVC).
- **`[M2]`** Opened Sec. 1.1 with L1 64-byte cache-line locality vs. `std::list`; added `reserve` vs. `resize` UB trap, `push_back` vs. `emplace_back`, `noexcept` move (`move_if_noexcept`), separated `std::deque` fixed-chunk footnote (pointers/refs survive, iterators invalidate) from `std::vector` doubling, fixed `forward_list` (`insert_after`/`erase_after`) and `std::array` ("inline fixed-size aggregate, zero dynamic allocation").
- **`[M3]`** Narrated `map` vs. `unordered_map` in Sec. 1.2, traced `lower_bound`/`upper_bound`/`std::prev` on `{2, 5, 9}` (with C++17 `if`-init & bidirectional iterator gloss), told `multiset::erase(5)` war story, added Watch Out for $O(N)$ free `std::lower_bound(set)`, `if (mp[k] == 0)` silent insert (`contains`/`find`/`try_emplace`/`insert_or_assign`), `vector<bool>` proxy trap, `stack`/`queue::pop()` exception-safety `void` return, `unordered_map` rehash pointer stability, and $O(N)$ `priority_queue` range build.
- **`[M4]`** Added back-of-sorted-array heap mental model, traced `while (comp(arr[++i], pivot))` on `[5, 5, 5, 5]` under `a <= b`, wrote `a < b - 1e-6` counterexample explicitly, glossed `std::greater<>` and `decltype(cmp)`, and embedded Listing 1 (`int64_t` Dijkstra min-heap, `std::tie`, capturing-lambda PQ, transparent `std::less<>` lookup).
- **`[M5]`** Hooked Sec. 2 with `(a.begin(), b.end())` mismatch bug, explained `&Player::score` projection and `{}` default comparator, traced `fold_left` (`0 -> 50 -> 130 -> 170`) with `std::int64_t{0}`, qualified `lower_bound`/`upper_bound`/`binary_search`/`equal_range` as $O(\log N)$ on random-access only ($O(N)$ on `set`/`map`), added `inplace_merge`, sorting/selection triage, `ranges::dangling`/`borrowed_range`, `clamp` UB precondition, `fold_left_first` (`optional`), `contains` (`bool`), `sort` ("typically introsort"), `sort_heap` $O(N \log N)$, and embedded Listing 2.
- **`[M6]`** Traced Coordinate Compression step-by-step on `{100, -5, 100, 42} -> {-5, 42, 100, 100} -> {-5, 42, 100} -> {2, 0, 2, 1}` in Sec. 2.1, contrasted erase-remove and `map` erase-in-loop UB with C++20 `std::erase`/`std::erase_if` (in container headers), and embedded Listing 3 (`std::span<const int>`).
- **`[M7]`** Placed Safe Sentinels (`INF = max()/4`) in Sec. 3.1 alongside `accumulate(..., 0)` 32-bit trap, `reduce`/`inclusive_scan` associativity, `gcd`/`lcm` & `abs(INT64_MIN)` UB, non-negative `safe_mod`, `std::midpoint`, and Listing 4.
- **`[M8]`** Motivated `<bit>` via hardware `POPCNT`/`TZCNT`, added `x = 0, 1, 2, 3, 4, 8` table, added dedicated `std::bitset<M>` callout card (`reachable |= (reachable << 7)`, `.test()` vs. `[]`, `.to_ullong()` `overflow_error`, non-portable `_Find_first()`), step-traced `i-- > 0` on `n = 3` and 4-bit `idx & (~idx + 1)` on `12 = 1100_2`, and embedded Listing 5.
- **`[M9]`** Explained `|` overloading, step-traced pull demand (`2->4, ..., 10->100 = 220`), embedded `fig:m00b_lazy_pipeline`, stated P2415R2 `owning_view`/`ref_view` $O(1)$ move rules, warned on `views::filter` `begin()` caching (non-`const`-iterable, predicate-flip UB) and dangling views, added plain-`for`-loop advice and "When to Materialize" + Listing 6 (`enumerate`, `pairwise`, `slide`, `ranges::to`).
- **`[M10]`** Hooked Sec. 5 with $O(N^2)$ `s = s + c` and `substr` beyond SSO (15B/22B), explained pass-by-value 16B `string_view`, embedded `fig:m00b_view_lifetime`, warned on dangling temporary/reallocation, non-null-terminated `sv.data()`, and unchecked `remove_prefix`/`remove_suffix` UB, motivated `std::format`/`std::println` (including range printing) over sticky `iostream`, and embedded Listing 7.
- **`[M11]`** Explained Stack vs. Heap + Stack Overflow, embedded `fig:m00b_memory_layout` (64-bit ABI + raw `new` disclaimer), expanded `std::span` rules (`subspan` UB, no `.at()`/braced-init in C++23), built 3-rung ownership ladder (flat `vector` arena -> `unique_ptr` + skewed-tree destructor stack-overflow warning -> `shared_ptr`/`make_shared`/`weak_ptr`), contrasted `optional`/`expected`/`variant` (`*empty` UB, `optional<bool>{false}` truthiness, `.transform`/`.value_or`), and embedded Listing 9.
- **`[M12]`** Removed stray `std::jthread`/`scoped_lock` row, taught `auto [k, v]` vs. `const auto& [k, v]`, capture dangling, full C++23 Deducing `this` origin story, `std::move` myths + Value Categories + NRVO (`return std::move(res)` anti-pattern), `[[nodiscard]]`/`noexcept`/`constexpr`, `<concepts>` shorthand (`template <Concept<Args...> T>`), accurate `unsigned_integral` & 32-bit shift UB notes, narrow-unsigned `-Wconversion` cast & `[lo, hi)` comment, and embedded Listing 10.
- **`[M13]`** Stated all 3 ISO preconditions for Fast I/O (`sync_with_stdio(false)` before I/O, never mix `printf`/`scanf`, `'\n'` not `std::endl`), explained `h1 ^ h2` collisions (`{1, 2}` vs. `{2, 1}`, `{x, x} == 0`), golden-ratio `0x9e3779b97f4a7c15ULL`, libstdc++ identity-hash $O(N^2)$ collision attacks, and embedded Listing 11 (`SplitMix64` + `PairHash` + `reserve`/`max_load_factor(0.7f)`).
- **`[M14]`** Distributed 8 compact `tryitbox` drills across the chapter (inline `ex1`–`ex6` after Secs. 1, 2, 3, 5, 6, 7 + synthesis `ex7`–`ex8` in Sec. 8 after Rapid Triage & 3 Blank-Editor Decision Walkthroughs), covering all 6 modes (`Derive`, `Trace`, `Edge Cases`, `Debug`, `Twist`, `Triage`), with `\label{sol:ex1}`–`\label{sol:ex8}` and 1-line `\trapnote` diagnostics fixing every item in `[M14]`.
- **`[M15]`** Synced preamble verbatim with `canonical_preamble.tex` (`hyperref` last, `\subsectionbreak` = `\Needspace*{11\baselineskip}`, canonical `\titlespacing*`, `\AddToHook{env/lstlisting/before}{\Needspace*{12\baselineskip}}`, canonical beat/box macros, synced `morekeywords=[2]`), widened `<bit>` and Syntax table columns, and zero `(void)x;` boilerplate across all 11 listings.
- **`[M16]`** Expanded and normalized `\idxterm` to **18** singular Title Case entries (listed below).

### Expansions
- **`[E1]`** Added Section 6.2 (*Flat 1D Buffer + C++23 `std::mdspan` vs. Jagged 2D Vectors*) pairing `fig:m00b_flat_vs_jagged` and Listing 8.
- **`[E2]`** Added *Systems and Extended-Precision Helpers* block in Section 3.1 covering `__int128`, `<charconv>` `std::from_chars`, and C++23 `std::unreachable()`.
- **`[E3]`** Embedded all 5 verified `fig:m00b_*` figures verbatim with adjacent explanatory prose and citations.
- **`[E4]`** Emitted exact Pending `00.problem_solving_guide.tex` Sync Queue bullet in Section 5 below.

---

## 3. Complete `\idxterm` Inventory (18 Entries)
1. `\idxterm{Undefined Behavior}` (Front Matter `prereqbox`)
2. `\idxterm{Amortized Analysis}` (Front Matter `prereqbox`)
3. `\idxterm{Vector Reallocation}` (Sec. 1.1)
4. `\idxterm{Strict Weak Ordering}` (Sec. 1.3)
5. `\idxterm{Comparator Polarity}` (Sec. 1.3)
6. `\idxterm{Coordinate Compression}` (Sec. 2.1)
7. `\idxterm{Safe Infinity Sentinel}` (Sec. 3.1)
8. `\idxterm{Safe Midpoint}` (Sec. 3.1)
9. `\idxterm{Bit Operation@Bit Operation (\texttt{<bit>})}` (Sec. 3.2)
10. `\idxterm{Bitset}` (Sec. 3.2)
11. `\idxterm{Range View@Range View (\texttt{std::views})}` (Sec. 4)
12. `\idxterm{String View}` (Sec. 5)
13. `\idxterm{Span}` (Sec. 6.1)
14. `\idxterm{RAII}` (Sec. 6.3)
15. `\idxterm{Optional}` (Sec. 6.3)
16. `\idxterm{Deducing This}` (Sec. 7.1)
17. `\idxterm{C++20 Concept}` (Sec. 7.1)
18. `\idxterm{Custom Pair Hashing}` (Sec. 7.2)

---

## 4. Numerical, Bitwise & Trace Calculations for Stage-4 Independent Verification
1. **Unsigned Wrap-Around (`prereqbox`):** `0uz - 1uz` ($2^{64} - 1 = 18{,}446{,}744{,}073{,}709{,}551{,}615 \approx 1.84 \times 10^{19}$) vs. `0u - 1u` ($2^{32} - 1 = 4{,}294{,}967{,}295$).
2. **Vector Doubling vs. $+1$ Growth (`prereqbox`, Ex 1 / Sol 1):**
   - Doubling $N = 8$: copies $= 1 + 2 + 4 = 7 < 8$.
   - Naive $+1$ $N = 8$: copies $= \sum_{k=1}^{7} k = 28$.
   - Doubling $N = 9$: copies $= 1 + 2 + 4 + 8 = 15 < 2 \times 9 = 18$; total writes $= 15 + 9 = 24 < 3 \times 9 = 27$.
3. **Strict Weak Ordering Fuzzy Counterexample (Sec. 1.3):** With `comp(a, b) = (a < b - 1e-6)`: $0$ ties with $0.8 \times 10^{-6}$, $0.8 \times 10^{-6}$ ties with $1.6 \times 10^{-6}$, yet $0 < 1.6 \times 10^{-6} - 10^{-6}$ (`true`).
4. **Priority Queue & Transparent Map Demo (`lst:m00b_pq_comparators`):** Returns `{7, Task{5, 10}, 1}`.
5. **Fold Trace (Sec. 2, `lst:m00b_ranges_folds`):** `{"Alice", 50}`, `{"Bob", 80}`, `{"Charlie", 40}` $\implies$ accumulator $0 \to 50 \to 130 \to 170$, best = `"Bob"`.
6. **Coordinate Compression Traces (Sec. 2.1, Ex 2 / Sol 2):**
   - `{100, -5, 100, 42}` $\to$ sorted `{-5, 42, 100, 100}` $\to$ unique `{-5, 42, 100}` $\to$ ranks `{2, 0, 2, 1}`.
   - `{40, -10, 40, 5}` $\to$ sorted `{-10, 5, 40, 40}` $\to$ unique `{-10, 5, 40}` $\to$ ranks `{2, 0, 2, 1}`.
7. **Midpoint & Overflow Pairs (Sec. 3.1, Ex 3 / Sol 3, `lst:m00b_numeric_midpoint`):**
   - `std::midpoint(1, 2) == 1`, `std::midpoint(2, 1) == 2`.
   - `lo = 5e18, hi = 7e18`: `lo + hi = 12e18 > INT64_MAX (9223372036854775807)`.
   - `lo = -5e18, hi = 5e18`: `hi - lo = 10e18 > INT64_MAX`; `std::midpoint(-5e18, 5e18) == 0`.
   - `INF = INT64_MAX / 4 = 2305843009213693951 ≈ 2.30e18`; `INF + INF + INF = 6917529027641081853 < INT64_MAX`.
   - `safe_mod(-7, 5) == 3` (`-7 % 5 == -2`, `-2 + 5 == 3`).
8. **`<bit>` Boundary Table & Lowbit (Sec. 3.2, `lst:m00b_bit_bitset_ssize`):**
   - `x = 0u, 1u, 2u, 3u, 4u, 8u`: `bit_width` = `(0, 1, 2, 2, 3, 4)`; `bit_floor` = `(0, 1, 2, 2, 4, 8)`; `bit_ceil` = `(1, 1, 2, 4, 4, 8)`; `has_single_bit` = `(F, T, T, F, T, T)`.
   - `mask = (1ULL << 40) | (1ULL << 3)`: `popcount == 2`, `countr_zero == 3`.
   - `idx = 12 = 0b1100`: `~idx` (4-bit) `= 0b0011`, `~idx + 1 = 0b0100`, `idx & (~idx + 1) = 4`.
   - `bitset<256>` shift: `0b00000001 | (0b00000001 << 7) = 0b10000001` (bits 0 and 7 set).
9. **Lazy Pipeline Trace (Sec. 4, Ex 4 / Sol 4, `lst:m00b_views_cookbook`):**
   - Pulled evens: $2 \to 4, 4 \to 16, 6 \to 36, 8 \to 64, 10 \to 100$; sum $= 220$; halts at $x = 10$.
10. **Format Specifiers & Trimmed Tag (Sec. 5, `lst:m00b_string_view_format`):**
    - `42` in `{:05d}` $\to$ `"00042"`, `{:b}` $\to$ `"101010"`, `{:x}` $\to$ `"2a"`; `3.14159` in `{:.2f}` $\to$ `"3.14"`.
    - `format_trimmed_tag("  hi  ") == "[hi] (len=02)"`.
11. **Accumulate Overflow (Ex 7 / Sol 7):** $10^5 \times 10^5 = 10^{10} > \text{INT32\_MAX} = 2{,}147{,}483{,}647$.
12. **Golden-Ratio Constant & `PairHash` Demo (Sec. 7.2, `lst:m00b_fast_io_splitmix`):**
    - $\lfloor 2^{64} / \varphi \rfloor = \texttt{0x9e3779b97f4a7c15}$ (exact integer floor check).
    - `pair_hash_demo()`: `42 + 99 = 141`.

---

## 5. Pending `00.problem_solving_guide.tex` Sync Queue Entry (`[E4]` — For Phase E5.2)

- **Module 00B (`00.cpp_reference.tex`, Module Registry L852):** Update the `m00b` summary entry in `learning_materials/00.problem_solving_guide.tex` to reflect expanded C++23 coverage: overflow-safe `std::midpoint` & `INF = max()/4`, `<bit>` & `std::bitset<M>` word-level DP, C++23 views cookbook (`enumerate`, `pairwise`, `slide`, `ranges::to`), `std::span` + flat-buffer `std::mdspan`, `std::optional` / `std::expected` + RAII ownership ladder, C++23 deducing `this` recursive lambdas, associative container traps ($O(N)$ free `lower_bound(set)`, silent `mp[k]` insert), and randomized `SplitMix64` anti-hack hashing.
