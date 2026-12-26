# Stage 2 Editorial Revision Brief — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

- **Deliverable:** E4.1 (`m12`)
- **Target File:** `learning_materials/12.bit_manipulation_and_bitmasks.tex`
- **Baseline:** `31` pages, `0` errors, `1` warning (`headheight=15pt`), `cpp_checked=4`
- **Stage 3A Decisions:** `C++ Work Needed: YES` (`cpp-engineer` -> `5` standalone C++23 listings) | `Diagram Work Needed: YES` (`diagram-artist` -> `3` new TikZ figures + `3` upgraded/fixed TikZ figures)
- **Editorial Charter:** Zero numeric page/subsection caps; warm "Human Explaining to Another Human" whiteboard voice in crisp 4–5 rendered PDF line (~60–80 word) paragraphs; 100% Prose-to-Code Parity; strict zero-interactivity wording; strict platform-agnostic rule; Home vs. Consumer `\modlink` boundaries.

---

## 1. Clean-Slate Rewrite Scope (Rule 5)

Preserve the canonical visual shell (synced verbatim to `.agents/skills/learning-materials/references/canonical_preamble.tex`), top-level **Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections**, verified diagrams (`fig:m12_bit_anatomy` and `fig:m12_twos_complement_lsb` kept intact with `m12_` label prefixes), and all immutable historical **Version History** rows.

**Discard legacy prose and rewrite fresh from a blank whiteboard** for:
- **Front Matter (`overviewbox` & `prereqbox` polish):** Replace reference-sheet opener with a curiosity hook; add a 4-bit visual index ruler to `prereqbox`.
- **Section 1 (Opener, Sec. 1.1 & Sec. 1.2):** Balance-scale binary-weights puzzle, Dominance Law (`$\sum_{i=0}^{k-1} 2^i = 2^k - 1$`), mental power-of-two anchors, and 4-bit binary car odometer model for Two's Complement.
- **Section 2 (Full Clean-Slate Rewrite across Sec. 2.1–2.8):** Operators & shifts (logical vs. arithmetic), blank-page `$x \mathbin{\&} (-x)$` discovery, Kernighan + set-bit iteration + Range Bitwise AND, `<bit>` toolkit, XOR invariants + Two-Unique Partitioning + Period-4 XOR + Prefix XOR + Hash-Map Subarray XOR + 26-bit Parity Bitmasks, Column Ledger (Arithmetic-Bitwise Bridge, Mod-`$K$` with negative bit-31 safety, Pairwise Bitwise Sums, Bit-Migration Sum-of-Squares with reachability + optimality proofs), Bitwise AND/OR Suffix Monotonicity (Log-Trick), and Linear XOR Basis over `$\mathbb{F}_2$`.
- **Section 3 (Full Clean-Slate Rewrite across Sec. 3.1–3.6):** Bitmask Subset Representation & 26-bit Character Signatures, `$O(3^N)$` Submask Enumeration + Submask Partition DP, Fixed-Size Combinations (Gosper's Hack) & Binary Gray Code, State Compression & Bitmask DP Patterns (1D `popcount`-Compressed Assignment DP + 2D TSP DP), SOS DP (`$O(N \cdot 2^N)$`), and `std::bitset<N>` Word-Level Parallelism (`$O(N^2/64)$`).
- **Section 4 (Full Clean-Slate Rewrite — 6+ Zero-Duplication Worked Examples):** Scrap filler/duplicate Ex 4.1, 4.3, 4.4 (which copied Fig. 5 on `mask = 11`) and author cold-problem inner-monologue traces.
- **Section 5 (Rewrite via Stage 3A `sec5_code.tex` + Warm Prose Bridges):** Full Prose-to-Code Parity across `5` standalone C++23 listings.
- **Sections 6, 7, 8 & Practice Sheet / Solutions:** Rebalanced 6-mode drills with disguised cold-start Triage scenarios, complete Glossary, synced complexity caps, and zero box fatigue.

---

## 2. Numbered Issue & Expansion Ledger

### `[BLOCKER]` Items (Must Resolve 100%)
- **`[B1]` Untaught & Premature Exercises (`ex1`, `ex4`, `ex9`, `ex10`):**
  - Move `$x \mathbin{\&} (-x)$` out of `ex1` (keep `ex1` strictly on 8-bit two's complement negation + modular addition check) and place an LSB drill after Sec. 2.2.
  - Teach Two-Unique XOR Partitioning (Sec. 2.5), Column Ledger mod-`$K$` (Sec. 2.6), and 1D `popcount`-compressed Assignment DP (Sec. 3.4) *before* quizzing them; align Sec. 6 with Ex 9A (`$O(N \cdot 2^N)$` 1D assignment vs. `$O(N^2 \cdot 2^N)$` 2D TSP).
- **`[B2]` False `INF = INT_MAX / 2` Overflow Claim & TSP 32-bit `int` / Shift Bugs:**
  - Upgrade `TravellingSalesperson::solve` to `std::int64_t` (`INF = max() / 4`), flatten `dp` to 1D (`num_masks * n`), step `mask += 2`, guard `$n \le 18$` (or `$n \le 20$` before `1ULL << n`), return `std::optional<std::int64_t>`, and fix Ex 11(2) to use `INF = INT_MAX` (where `dp[mask][u] + INF` genuinely triggers signed overflow UB) rather than `INT_MAX / 2`.
- **`[B3]` Missing `$A, B \ge 0$` Precondition in Bit-Migration Sum-of-Squares:**
  - Explicitly require `$A, B \in \mathbb{Z}_{\ge 0}$` in Sec. 2.6, Worked Example, and Ex 14; note in Sol. 14's trap note that `$(A \mathbin{\&} B) + (A \mid B) = A + B$` holds for all two's complement integers while `$A \mathbin{\&} B \le \min(A, B)$` and `$2(A - A')(B - A') \ge 0$` fail on negatives (e.g., `$A = -3, B = 2 \implies 0^2 + (-1)^2 = 1 < 13$`).
- **`[B4]` Sol. 1 One's-Complement Factual Error:**
  - Fix Sol. 1's trap note: `~13 = 11110010_2` is the one's complement encoding of `$-13$` (exact), which evaluates to `$-14$` (off by `1`) only when interpreted in two's complement.
- **`[B5]` `PrefixXorQueryEngine::query` `SIZE_MAX` Wraparound & Ambiguous `0` Return:**
  - Replace `right + 1 >= prefix_.size()` with wrap-free `right >= prefix_.size() - 1`, template on `BitUnsigned T = std::uint64_t`, and return `std::optional<T>` (`std::nullopt` on invalid bounds so valid zero-XOR ranges are distinguishable). State `$0 \le L \le R < N$` in the Range XOR Formula Box.
- **`[B6]` `bit_utils` Unchecked Shift UB, Narrow-Type Promotion & `<bit>` Concept Error:**
  - Replace `std::unsigned_integral` with a `BitUnsigned` concept strictly matching standard unsigned integer types (`unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, `unsigned long long` — excluding `bool` and `char8_t`/`char16_t`/`char32_t`). Guard `k >= std::numeric_limits<T>::digits` safely and explicitly `static_cast<T>` narrow-type bitwise results so `-Wconversion -Wsign-conversion` produces `0` warnings.

### `[MAJOR]` Items (Must Resolve 100%)
- **`[M1]` Preamble, `headheight=22pt`, `\modlink`, `m12_` Labels & `\idxterm` Budget:** Sync preamble verbatim with `canonical_preamble.tex` (`headheight=22pt`, `hyperref` last, `\providecommand{\modlink}[2]{#2}`, `\whybeat`, `\subsectionbreak` `11\baselineskip`, `\arraystretch=1.32`, `\small` TOC). Prefix ALL non-`sol:` labels with `m12_` and `\ref{...}` every figure/table in prose. Wrap cross-module mentions in `\modlink{m01}`, `m02`, `m04`, `m05`, `m06`, `m09`, `m16`. Expand `\idxterm` from `7` to `16–19` Title Case singular `makeindex`-safe entries.
- **`[M2]` Warm `overviewbox` & `prereqbox`:** Curiosity hook (`$O(1)$` word-level hardware operations, not claiming `$O(3^N)$` runs in 1 cycle) + 4-bit visual index ruler in `prereqbox`.
- **`[M3]` Section 1 (Binary Foundations & Two's Complement Odometer):** Balance-scale puzzle, Dominance Law (`$2^k - 1$`), `$2^{10}/2^{20}/2^{30}$` estimation anchors, 4-bit binary car odometer model, two extra 4-bit addition checks (`+5 + (-3) = +2`, `(-2) + (-3) = -5`, `$-8 \equiv +8 \pmod{16}$`), exact domain `$x \in [-2^{N-1}+1, 2^{N-1}-1]$` vs. universal `$(\sim x) + 1 \equiv -x \pmod{2^N}$`, gloss *parity*, *one's complement*, and `$\equiv$`/`$\pmod m$`.
- **`[M4]` Section 2.1 (Operators, Shifts & Range Masks):** Vivid mental models for AND/OR/XOR/NOT, 4-bit traces for all four primitives and bit-range masks `((1ULL << len) - 1) << pos`, unsigned `<<` modulo `$2^W$` (exact iff `$x < 2^{W-k}$`), floor `$\lfloor \cdot \rfloor$`, and unsigned logical right shift vs. signed arithmetic right shift (`(-5) >> 1 == -3` vs. `-5 / 2 == -2`).
- **`[M5]` Section 2.2 (`$x \mathbin{\&} (-x)$` Discovery & Unsigned Negation Bridge):** Narrate blank-page discovery (`~x` -> `+1` -> `-x`), bridge unsigned modulo-`$2^W$` negation (`0 - x == (~x) + 1`) & `static_cast<T>`, link `\modlink{m16}{Module~16}` for Fenwick Trees, write "`$O(1)$` bitwise operations".
- **`[M6]` Section 2.3 (Kernighan, `$x = 0$` Watch-Out, Set-Bit Iteration & Range AND):** Unsigned precondition (`$x = 0 \implies 0$`, signed `INT_MIN - 1` UB), worst-case `$0 \le K \le \lfloor \log_2 x \rfloor + 1 \le W$`, prominent `$x = 0$` power-of-two `watchoutbox`, `$O(\text{popcount})$` set-bit iteration idiom (`std::countr_zero` + `m &= m - 1`).
- **`[M7]` Section 2.4 (C++20/23 `<bit>` Toolkit):** Hardware instructions (`POPCNT`/`TZCNT`/`LZCNT`), width-dependent vs. width-independent helpers, `$x = 0 \to W$` for `countr_zero`/`countl_zero`, `$x \le 2^{W-1}$` UB bound on `bit_ceil`, `static_cast<int>(std::bit_width(val)) - 1` bridge + `$x = 0$` underflow warning, captioned `tab:m12_cpp_bit_header`.
- **`[M8]` Section 2.5 (XOR Invariants, Two-Unique Partitioning, Prefix XOR & Subarray XOR):** Light-switch parity / XOR encryption hook, Two-Unique Partitioning (`$a \ne b$` precondition + twin-glue proof), concrete numeric Prefix XOR array `$P = [0, 4, 3, 1, 8, 13, 12]$` (`$P[0] = 0$` sentinel + `\modlink{m04}{Module~04}` recap).
- **`[M9]` Section 2.6 (Column Ledger Mod-`$K$` & Bit-Migration Proofs):** Mod-`$K$` reconstruction + signed bit-31 `std::bit_cast` safety; all 4 pairs in `$\{0, 1\}^2$` checked; plain-English *convex* definition; 3-line reachability sweep & exchange optimality proof for greedy sum-of-squares packing.
- **`[M10]` Section 3.1 (Bitmask Subset Representation):** Distinguish `uint64_t` (`$N \le 64$`) vs. `$2^N$` DP table (`$N \le 20$`); worked 4-bit set-ops example (`$0101_2, 0110_2$`); `$2^N$` iteration loop; Set Complement `full_mask ^ mask` vs. `~mask` trap (`$0 \le N < 64$`, `~0ULL` for `$N = 64$`); gloss *Cardinality*.
- **`[M11]` Section 3.2 (Submask Enumeration Proof & Submask Partition DP):** Masked-countdown mental model, 2-sentence immediate-predecessor no-skip proof, move `for` loop + `if (sub == 0) break;` into main prose, `\modlink{m01}{Module~01}` for Binomial Theorem, and full **`$O(3^N)$` Submask Partition DP** (`dp[mask ^ sub] + cost[sub]`, `sub > 0` self-loop warning).
- **`[M12]` Split Section 3.3 -> Gosper's Hack (`3.3`) + Bitmask DP (`3.4`):**
  - `3.3` Gosper's Hack: binary `next_permutation` intuition, `/ c` $\to$ `>> countr_zero(set)`, strict `$1 \le K < N \le 64$` + termination (`r >= 2^N` / `r == 0` for `$N = 64$`) + `k == 0`/`k == 64` cases, fix "lexicographical" $\to$ "ascending numerical (colexicographical) order", place Ex 7 here.
  - `3.4` Bitmask DP: `\modlink{m06}{Module~06}` consumer recap; 1D `popcount`-compressed Assignment DP (`$O(N \cdot 2^N)$`, `$N \le 20$`); 2D TSP (`$O(N^2 \cdot 2^N)$`, synced strictly to `$N \le 18$`) with **4-city overlapping-subproblem trace** (`dp[1111_2][3]`), state/transition complexity derivation, `$u \in \text{mask}, v \notin \text{mask}$`, `dp[1][0] = 0` rotation symmetry, closure step, and monotonic `mask` topological order.
- **`[M13]` Section 4 (6+ Zero-Duplication Worked Examples):** Scrap Ex 4.1, 4.3, 4.4; author rich inner-monologue worked examples across Two-Unique Partitioning, Range AND & Subarray XOR / Parity Palindrome, Column Ledger Mod-`$3$` (negatives) & Sum-of-Squares (showing explicit 3-swap path `[2,6,5,8] -> [2,4,7,8] -> [2,4,0,15] -> [0,6,0,15]`), 1D Assignment DP, 4-City TSP Bitmask DP, and `$O(3^N)$` Minimum-Bins Submask Partition DP.
- **`[M14]` Section 5 (Full Prose-to-Code Parity):** `5` standalone C++23 listings (`sec5_code.tex`) with warm explanatory bridge prose for every guard.
- **`[M15]` Section 6 & 7 (Cold-Problem Triage & Complexity Reference):** Gloss Meet-in-the-Middle (`\modlink{m05}{Module~05}`), split Static Prefix XOR vs. Prefix XOR + Hash Map & 1D Assignment (`$N \le 20$`) vs. 2D TSP (`$N \le 18$`), add consumer handoffs to `\modlink{m09}{Module~09}` (Bitwise Trie) & `\modlink{m16}{Module~16}` (Fenwick XOR), standardize Column Ledger `$O(B \cdot N)$`/`$O(B)$`, use `xltabular` if `> 15` rows.
- **`[M16]` Layout Rhythm, Box Fatigue & Rebalanced 6-Mode Drills:** Fix Fig. 3 red `bFlip` -> `accentamber` & `$0^m$`/`$\land$`, polish Fig. 4 & Fig. 5, weave narrative bridges between all boxes (zero 3–4 stacked cards), eliminate 1-line widows/clubs, disguise Ex 9 Triage scenarios, test precedence/`sub == 0`/signed bit-31/`INF = INT_MAX` bugs, remove "without loss of generality" in Ex 14, balance Practice Sheet cleanly across 2 pages.
- **`[M17]` Complete Section 8 Glossary:** Add all omitted concepts (*Parity*, *One's Complement*, *Prefix XOR*, *Gosper's Hack*, *Column Ledger*, *Convex Objective*, *Cardinality*, *Lattice*, *Undefined Behavior*, *Meet-in-the-Middle*, *Hamming Weight*, *Linear XOR Basis*, *Binary Gray Code*, *SOS DP*, *Log-Trick*, *Bitset*) and symbols (`$\cup, \cap, \setminus, \triangle, |S|, \equiv, \pmod m$`).

### `[EXPANSION]` Items (All Accepted Under Rule 4)
- **`[E1]` Dominance Law & Arithmetic-Bitwise Bridge Identities:** `$\sum_{i=0}^{k-1} 2^i = 2^k - 1$` (with greedy MSB-first intuition + `\modlink{m09}{Module~09}` Trie handoff) and `$A + B = (A \oplus B) + 2(A \mathbin{\&} B) = (A \mid B) + (A \mathbin{\&} B)$` + overflow-free midpoint `$\lfloor (A+B)/2 \rfloor = (A \mathbin{\&} B) + ((A \oplus B) \gg 1)$` for `$A, B \ge 0$`.
- **`[E2]` Range Bitwise AND `[L, R]`, Period-4 Consecutive XOR & Bitwise AND/OR Suffix Monotonicity ("Log-Trick"):** `$O(\log R)$` Kernighan & `$O(1)$` common-prefix Range AND; `$0 \oplus \dots \oplus N$` period-4 formula (`$N, 1, N+1, 0$`); Log-Trick proving suffix AND/OR ending at `$R$` takes at most `$B + 1$` distinct values (`$O(N \cdot B)$`).
- **`[E3]` Subarray XOR Equals `$K$` (Prefix XOR + Hash Map) & 26-Bit Character-Set / Parity Bitmasks:** `freq[pref ^ K]` (`freq[0] = 1`), disjoint-word check `(maskA & maskB) == 0`, and longest palindrome-rearrangeable substring (`mask ^= 1U << c`, checking `mask` and `mask ^ (1U << b)`).
- **`[E4]` Pairwise Bitwise Sums (`$O(B \cdot N)$`) & Linear XOR Basis over `$\mathbb{F}_2$` (`$O(N \cdot B)$`):** Column-ledger formulas for `$\sum_{i<j}$` XOR/AND/OR; concrete "one pivot per highest bit" explanation of `XorBasis` (`insert`, `max_xor`, `can_form`, `$2^{\text{rank}}$`).
- **`[E5]` Binary Gray Code, SOS DP (`$O(N \cdot 2^N)$`) & `std::bitset<N>` Word-Level Parallelism (`$O(N^2/64)$`):** `$G(i) = i \oplus (i \gg 1)$` + 1-bit transition proof via LSB + inverse; SOS DP bridging `$N = 15 \to 20$`; `std::bitset<N>` for 0/1 Subset Sum (`dp |= dp << w`) and fast set/graph intersections (cross-referencing `\modlink{m00b}{Module~00B}`).
- **`[E6]` 3 New TikZ Diagrams + 3 Upgraded/Fixed TikZ Diagrams:** `fig:m12_column_ledger`, `fig:m12_gospers_hack`, `fig:m12_tsp_bitmask_dp`, plus upgraded `fig:m12_kernighan_strip`, `fig:m12_prefix_xor`, and `fig:m12_submask_lattice`.

---

## 3. Stage 3A — C++23 Worklist (`cpp-engineer`)

- **Output Files:** `.agents/scratch/m12/stage3/sec5_code.tex` and `.agents/scratch/m12/stage3/cpp_test_report.md` (NEVER edit `learning_materials/` directly; use `/tmp/m12_cpp_test/` for scratch compilation/execution and delete before finishing).
- **Compiler Gate:** Compile every standalone listing (and a unified test harness with ASan+UBSan) using `g++ -std=c++23 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion` with **0 errors, 0 warnings**.
- **5 Standalone Listings Required (every listing MUST have explicit `#include` headers, zero `using namespace std`, `[[nodiscard]]`, and `BitUnsigned` concept excluding `bool`/char types):**
  1. **Listing 5.1 — Fundamental Bit Utilities & `<bit>` Wrappers (`bit_utils`):** `BitUnsigned` concept; bounds-guarded `test_bit`/`set_bit`/`clear_bit`/`toggle_bit` (explicit `static_cast<T>` for `uint8_t`/`uint16_t`); `lowest_set_bit`; `clear_lowest_set_bit`; `popcount`; `is_power_of_two`; `lowest_bit_index`; `highest_bit_index` (`static_cast<int>(std::bit_width(val)) - 1`); `for_each_set_bit` (`std::countr_zero` + `m &= m - 1`); `range_bitwise_and(L, R)` (`$O(1)$` common prefix + Kernighan note); `consecutive_xor_0_to_n(n)`; `gray_encode`/`gray_decode`.
  2. **Listing 5.2 — XOR Toolkit (`PrefixXorQueryEngine`, `find_two_uniques`, `count_subarrays_with_xor`, `longest_palindrome_rearrangeable`):**
     - `PrefixXorQueryEngine<BitUnsigned T = std::uint64_t>` with wrap-safe `if (left > right || right >= prefix_.size() - 1) return std::nullopt;` returning `std::optional<T>`.
     - `find_two_uniques(std::span<const std::int32_t>)` returning `std::pair<std::int32_t, std::int32_t>` (unsigned-safe for `INT32_MIN` via `std::bit_cast<std::uint32_t>`).
     - `count_subarrays_with_xor(std::span<const std::uint32_t>, std::uint32_t target)` returning `std::int64_t`.
     - `longest_palindrome_rearrangeable(std::string_view s)` (26-bit Parity Bitmask, lowercase `'a'..'z'` safely guarded, returning `std::size_t`).
  3. **Listing 5.3 — Column Ledger, Bitwise Log-Trick & Linear XOR Basis:**
     - `find_unique_among_k_copies(std::span<const std::int32_t>, int k)` (mod-`$K$` column count with unsigned bit-31 assembly `std::uint32_t{1} << b` + `std::bit_cast<std::int32_t>` for negative values).
     - `max_sum_of_squares_after_bit_ops(std::span<const std::uint32_t>, std::size_t k)` (greedy column repacking modulo `$10^9 + 7$` or exact `std::uint64_t` with overflow-safe modular arithmetic; clearly document).
     - `count_subarrays_with_or(std::span<const std::uint32_t>, std::uint32_t target)` (Log-Trick `$O(N \cdot B)$` using compact `std::vector<std::pair<std::uint32_t, std::int64_t>>` — no slow hash map inside inner loop!).
     - `XorBasis` (`std::array<std::uint64_t, 64>` with `insert`, `max_xor`, `can_form`, `rank`).
  4. **Listing 5.4 — Submask Enumeration, Gosper's Hack & SOS DP:**
     - `for_each_submask<BitUnsigned T>` (template supporting 32/64-bit masks; stops cleanly after `0`).
     - `for_each_k_combination(unsigned int n, unsigned int k, ...)` using `std::uint64_t{1}` / `~std::uint64_t{0}`, safe on `k == 0`, `k == 64`, `n == 64`, `k > n`.
     - `sos_subset_sums(std::vector<std::int64_t> f, unsigned int n)` (`$O(N \cdot 2^N)$` in-place SOS DP, guarded for `f.size() == (1ULL << n)` and `n <= 20`).
  5. **Listing 5.5 — Bitmask DP & `std::bitset` Word-Level Parallelism:**
     - `min_assignment_cost(const std::vector<std::vector<std::int64_t>>& cost)` (`$O(N \cdot 2^N)$` 1D `dp[mask]` with `std::popcount(mask)`, `$n \le 20$` guard, `std::optional<std::int64_t>`).
     - `min_bins_submask_dp(std::span<const std::int64_t> weights, std::int64_t capacity)` (`$O(3^N)$` Submask Partition DP using `sub > 0` loop, `$n \le 15$` guard, `std::optional<int>`).
     - `TravellingSalesperson::solve(const std::vector<std::vector<std::int64_t>>& cost)` (flattened 1D `dp[mask * n + u]`, `INF = max() / 4`, `mask += 2`, `$n \le 18$` guard, set-bit iteration via `std::countr_zero` + `m &= m - 1`, `std::optional<std::int64_t>`).
     - `can_achieve_subset_sum<std::size_t MaxSum>(std::span<const std::size_t> weights, std::size_t target)` using `std::bitset<MaxSum + 1>` (`dp |= (dp << w)`).
- **Mandatory Live Runtime Unit Tests:** Edge cases (`0`, `1`, `INT32_MIN`, `INT32_MAX`, `UINT64_MAX`, `SIZE_MAX` query, `k >= bit_width`, `uint8_t`/`uint16_t` instantiations, `n = 64` Gosper, disconnected TSP graph, unreachable bin-packing item `> capacity`, empty inputs) + randomized differential fuzzing against brute force for `find_two_uniques`, `count_subarrays_with_xor`, `longest_palindrome_rearrangeable`, `find_unique_among_k_copies`, `count_subarrays_with_or`, `XorBasis`, `sos_subset_sums`, `min_assignment_cost`, `min_bins_submask_dp`, and `TravellingSalesperson::solve`.

---

## 4. Stage 3A — Diagram Worklist (`diagram-artist`)

- **Diagram Work Needed:** `YES`
- **Output Files:** `.agents/scratch/m12/stage3/diagrams.tex` and `.agents/scratch/m12/stage3/diagram_report.md` (NEVER edit `learning_materials/` directly; use `/tmp/m12_diag/` for standalone `pdflatex` + `pdftoppm -png -r 150` rendering, inspect EVERY PNG, and delete `/tmp/m12_diag/` before finishing).
- **Strict Rules:** Use ONLY packages & TikZ libraries in `.agents/skills/learning-materials/references/canonical_preamble.tex` (`arrows.meta,positioning,decorations.pathreplacing`). Native A4 `15.3cm` frame width (zero `\resizebox` + `scale` double-scaling). Reserve red strictly for error/conflict/pruned states. Prefix all labels with `fig:m12_`.
- **6 Figures to Author / Upgrade and Visually Verify at 150 DPI:**
  1. **`fig:m12_kernighan_strip` (Upgrade existing Fig. 3):** Recolor `bFlip` from `red!70!black` to `accentamber`, replace `$0^m$`/`$1^m$` and `$\land$` with plain-English `and` and `$\underbrace{0 \dots 0}_{m}$` / `$\underbrace{1 \dots 1}_{m}$`, and tighten the left panel's vertical spacing so both panels balance with zero empty void.
  2. **`fig:m12_prefix_xor` (Upgrade existing Fig. 4):** Lower green `Target Subarray [2, 4]` frame bottom (`1.38 -> 1.22`) and shift `Prefix P[5]` down `0.15cm` so `idx 2/3/4 (target)` has balanced vertical padding.
  3. **`fig:m12_column_ledger` (NEW — Sec. 2.6):** Native `15.3cm` bit-matrix stacking `$A = [2, 6, 5, 8]$` into 4 vertical bit columns (`b3..b0`), showing per-column `count[k]` totals (`[1, 2, 2, 1]`) and greedy bit-migration repacking into `$v_1 = 15$`, `$v_2 = 6$` (`$15^2 + 6^2 = 261$`).
  4. **`fig:m12_submask_lattice` (Upgrade existing Fig. 5):** Offset step tag `#6` so it never crowds diagonal edge `10 -> 2`, and add a subtle dashed `accentteal` jump arrow from `8 (1000)` to `3 (0011)` highlighting the signature skip over `7, 6, 5, 4`.
  5. **`fig:m12_gospers_hack` (NEW — Sec. 3.3):** Native `15.3cm` bit-lane diagram (harmonized with `fig:m12_twos_complement_lsb`) tracing `$N = 6, K = 3, \text{set} = 22 = 010110_2 \to c = 000010_2 \to r = 011000_2 \to r \oplus \text{set} = 001110_2 \to \text{shifted tail } 000001_2 \to \text{next} = 011001_2 = 25$`.
  6. **`fig:m12_tsp_bitmask_dp` (NEW — Sec. 3.4):** Compact 4-city state-transition DAG showing how two distinct 3-step paths `$0 \to 1 \to 2 \to 3$` and `$0 \to 2 \to 1 \to 3$` collapse into a single shared DP state `dp[1111_2][3]` (keeping only the minimum cost before closing back to city `0`).
  *(Existing `fig:bit_anatomy` and `fig:twos_complement_lsb` already passed Persona 5 visual review cleanly and will be preserved verbatim by `prose-writer` with prefixed labels `fig:m12_bit_anatomy` and `fig:m12_twos_complement_lsb`.)*

---

## 5. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

1. Sync preamble verbatim with `.agents/skills/learning-materials/references/canonical_preamble.tex` (`headheight=22pt`, `\providecommand{\modlink}[2]{#2}`, etc.).
2. Execute Clean-Slate Rewrites across Front Matter & Sections 1–4, 6–8, and Back Matter fulfilling `[B1]`–`[B6]`, `[M1]`–`[M17]`, and `[E1]`–`[E6]` in warm "Human Explaining to Another Human" voice with crisp 4–5 rendered PDF line (~60–80 word) paragraphs.
3. Embed `.agents/scratch/m12/stage3/sec5_code.tex` (`5` listings) and `.agents/scratch/m12/stage3/diagrams.tex` (`6` verified figures) verbatim alongside `fig:m12_bit_anatomy` and `fig:m12_twos_complement_lsb` (`8` total figures), citing every figure/table via `\ref{...}` and ensuring 100% Prose-to-Code Parity.
4. Maintain `7`–`8` inline + `6` Practice Sheet `tryitbox` drills spanning all 6 modes (`Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`) with zero inline spoilers, disguised cold-start Triage scenarios, balanced Practice Sheet paging, and 1-line `\trapnote{...}` diagnostics in Solutions.
5. Audit `16–19` Title Case singular max-2-level `makeindex`-safe `\idxterm{...}` entries, wrap all cross-module links in `\modlink`, verify zero interactivity wording and strict platform-agnostic phrasing, and append one concise print-native `2026-12-26` Version History row (preserving all 7 existing historical rows untouched).
6. In `.agents/scratch/m12/stage3/writer_handoff.md`, map every `[B#]`/`[M#]`/`[E#]` ID, list all new numerical examples/exercises for Stage-4 Python auditing, and emit exact rows for the **Pending `00.problem_solving_guide` Sync Queue** (do NOT edit `00.problem_solving_guide.tex` directly).
