# Stage 3B Writer Handoff — `m10` (`learning_materials/10.greedy_algorithms.tex`)

- **Date:** `2026-12-23`
- **Target File Updated:** `learning_materials/10.greedy_algorithms.tex`
- **Verification Command:** `python3 learning_materials/verify_learning_materials.py learning_materials/10.greedy_algorithms.tex --strict-dir --cpp`
- **Status:** `[PASS] learning_materials/10.greedy_algorithms.tex (cpp_checked=8): 0 error(s), 0 warning(s)`
- **Figures Integrated Verbatim (`stage3/diagrams.tex`):** All 7 (`fig:m10_exchange_argument`, `fig:m10_greedy_failure`, `fig:m10_interval_partitioning`, `fig:m10_fractional_knapsack`, `fig:m10_huffman_trees`, `fig:m10_jump_horizon`, `fig:m10_gas_station_curve`), each anchored in its home subsection via `\ref{...}`; old displaced `fig:interval_scheduling` retired.
- **C++23 Listings Integrated Verbatim (`stage3/sec5_code.tex`):** All 8 (`5.1`–`5.8`), preceded by whiteboard "Reading the tricky lines" notes.
- **Version History:** All 8 historical rows preserved verbatim; 1 print-native `2026-12-23` row appended.

---

## 1. Clean-Slate Rewritten Sections (Charter Rule 5)

1. **Front Matter (`overviewbox` & `prereqbox`)** — Replaced flat summary with a curiosity-hook opener; rebuilt `prereqbox` with half-open vs. closed bracket discipline, all 3 Strict Weak Ordering axioms (including transitivity of incomparability + 3-element `NaN` contradiction), binary heap recap, summation/prefix sums, and `\modlink` references (`m04`, `m06`, `m07`, `m08`, `m13`, `m14`).
2. **Section 1 (`Foundations and Core Concepts`, `1.1`, `1.2`)** — Collided the US cashier story immediately with `{1, 3, 4}` target `6`; rewrote `1.1` around cross-examining an omniscient rival $O^*$ with distinct examples for Replacement Exchange (`fig:m10_exchange_argument`), Adjacent-Inversion Exchange (`[5, 2, 3]` SPT), and Greedy Stays Ahead (stepping-stone reach + 2-line interval finish-time domino step); rewrote `1.2` with `fig:m10_greedy_failure`, the 3-Way Greedy vs. Binary Search on Answer vs. DP triage, and the 4-Way Counterexample-Hunting Playbook.
3. **Section 2 (`2.1`–`2.9`)** — Split and rebuilt all core techniques with varied narrative openers, crisp 4–5 line paragraphs, zero box stacking, and zero hardcoded `\clearpage`:
   - `2.1` Interval Scheduling & Interval Piercing
   - `2.2` Interval Partitioning, 1D Weighted Sweep-Line & Interval Merging (+ Four-Way Interval Triage Matrix & `fig:m10_interval_partitioning`)
   - `2.3` Fractional Knapsack ($\varepsilon$-swap proof, zero-capacity free items, integer cross-multiplication, `fig:m10_fractional_knapsack`)
   - `2.4` Huffman Prefix-Free Codes & Minimum-Cost Rope Merging (David Huffman's 1951 story, prefix-free `'A':5,'B':3,'C':2`, sibling-exchange + subtree-collapse proof, exact $1.67 \times 10^{11}$ overflow, $K$-ary dummy-zero padding, `fig:m10_huffman_trees`)
   - `2.5` Two-Pointer Greedy Matching & Opposite-Direction Pairing (uncrossing Exchange proof + heavy+light boats)
   - `2.6` Furthest-Reach Jump Horizon & Minimum Interval Cover (Contiguous-Prefix Lemma, launchpad scouting, BFS-wave induction, stall guard, unsorted `[0, L]` cover, `fig:m10_jump_horizon`)
   - `2.7` Circular Gas-Station Tour (lifted-valley visual proof, explicit wrap-around algebra, Prefix-Minimum $\leftrightarrow$ Greedy-Reset equivalence, `fig:m10_gas_station_curve`)
   - `2.8` **NEW:** Regret Greedy ("Greedy With an Undo Button" via Max-Heap)
   - `2.9` **NEW:** Adjacent-Swap Comparator Derivation ("The Ordering Machine": Smith's Rule, SPT, EDF max lateness, largest concatenation `a + b > b + a` with transitivity proof)
4. **Section 3 (`The Greedy Problem-Solver's Workbench`)** — Scrapped recap filler; built Master 9-Pattern Speedup Map, 1-question Engine Selector, Two-Pass Bidirectional Local Greedy (`[1,3,5,3,2,1] -> 13` with proof), and Consumer Bridges (`m07`, `m06`, `m08`).
5. **Section 4 (`Worked Examples`)** — Replaced duplicate `[2,3,1,1,4]` and dry traces with 6 disguised cold-problem walkthroughs (`4.1`–`4.6`), each guarded with `\Needspace*{10\baselineskip}` and inner-monologue triage.
6. **Sections 6–9 & Back Matter** — Upgraded Section 6 to 3-Step Structural Diagnosis + 12-row pattern table; expanded Section 7 to 14 justified rows with `2.9cm` `Time` column and `O(\log N)^*` space precision; completed Section 8 Glossary (disambiguating leaf depth $d_i$ vs. fuel delta $\delta_i$ and lateness $\ell_i$ vs. rope length $L_i$); upgraded Section 9 URLs to `\url{https://...}`; refreshed Exercises `ex1`–`ex14` and Solutions `sol:ex1`–`sol:ex14`.

---

## 2. Checklist Mapping (`[B1]`–`[B6]`, `[M1]`–`[M13]`, `[E1]`–`[E6]`)

| ID | Summary of Resolution in `learning_materials/10.greedy_algorithms.tex` |
| --- | --- |
| `[B1]` | Full lifted-valley visual proof + wrap-around algebra + Prefix-Minimum $\leftrightarrow$ Greedy-Reset equivalence in Sec `2.7` (`fig:m10_gas_station_curve`), full trace table in Ex `4.5`, and verbatim Listing `5.7` (`circular_tour_start`). |
| `[B2]` | Verbatim Listing `5.1` (`max_events` with `std::optional<int>` and `ev.start >= ev.end` guard; `min_piercing_arrows` with closed `iv.start > iv.end` and strict `iv.start > *arrow_pos`); full rationale in Sec `2.1`. |
| `[B3]` | Verbatim Listing `5.3` (`std::isfinite` guards, `capacity == 0.0` still collects free zero-weight items, integer cross-multiplication comment); explained in Sec `2.3` and drilled in `ex3`. |
| `[B4]` | Delivered all `00A`-routed patterns in body + Section 5: 1D Weighted Sweep-Line & Interval Merging (`2.2`, `5.2`), Interval Piercing (`2.1`, `5.1`), Opposite-Direction Boats (`2.5`, `5.5`), Minimum Interval Cover (`2.6`, `5.6`), Adjacent-Swap Comparators (`2.9`, `5.8`). |
| `[B5]` | Standardized half-open `[s, f)` across scheduling, partitioning, sweep-line, merging, `fig:m10_exchange_argument`, `fig:m10_interval_partitioning`, Ex `4.1`A/`4.2`, and `ex13`; reserved closed `[s, f]` strictly for piercing and covering. |
| `[B6]` | Clarified `room_ends` stores the last finish time of *every room ever allocated (active or idle)* and proved why popping at most once (`if`, not `while`) makes `room_ends.size()` monotonically non-decreasing (`= K_min`) in Sec `2.2` and `5.2`. |
| `[M1]` | Added all 3 Strict Weak Ordering axioms including transitivity of incomparability + 3-element `1.0 ~ NaN ~ 2.0` contradiction in `prereqbox` and tested in `ex3`. |
| `[M2]` | Rewrote Sec `1.1` with omniscient-rival narrative, canonical ordering + left/right checks + no-leftover termination in Replacement Exchange, Adjacent-Inversion Exchange on `[5,2,3]`, and Greedy Stays Ahead on stepping-stone reach + explicit 2-line interval finish domino step. |
| `[M3]` | Added 3-Way Triage (`Greedy` vs. `Binary Search on Answer` `\modlink{m08}` vs. `DP` `\modlink{m06}`) and 4-Way Counterexample-Hunting Playbook in Sec `1.2`. |
| `[M4]` | Varied openers across Sec `2.1`–`2.9`, removed all hardcoded `\clearpage` in Sec 2–3, inserted human bridges between boxes, kept paragraphs crisp, and split dense `overviewbox` and Sec `2.7` formulas. |
| `[M5]` | Stated $s_i < f_i$, proved both overlap inequalities at $t = s_i$ ($s_j \le s_i$ and $f_j \ge \text{top} > s_i$), taught lobby tally-counter sweep-line intuition, and justified $O(N \log N)$ time / $O(N)$ space. |
| `[M6]` | Proved Fractional Knapsack with $\varepsilon = \min(w_i(1-x_i^*), w_j x_j^*) > 0$ alongside 1-kg intuition, noted $\sum w_i \le W$, stated finite non-negative preconditions, and justified $O(N \log N)$ time / $O(N)$ space. |
| `[M7]` | Rewrote Sec `2.4` with David Huffman's story, prefix-free `'A':5,'B':3,'C':2` (`15` bits), full sibling-exchange + subtree-collapse proof, $N=1$ rope (`0`) vs. Huffman (`1`-bit) contrast, $L_i \ge 0$, exact `166,892,800,000` ($\approx 1.67 \times 10^{11}$) overflow derivation, and $K$-ary dummy-zero padding (`fig:m10_huffman_trees`). |
| `[M8]` | Proved Two-Pointer Matching via uncrossing Exchange on $(D[i], S[j'])$ and $(D[i'], S[j])$, taught opposite-direction `min_boats` (half-open `[left, right)` avoiding unsigned underflow), and linked `\modlink{m13}{Module~13}`. |
| `[M9]` | Stated $N \ge 1, A[i] \ge 0$, proved Contiguous-Prefix Lemma and BFS-wave recurrence $E_{k+1} = \max_{0 \le j \le E_k}(j + A[j])$, narrated lazy commitment + stall guard $R_{\max} \le E_{\text{cur}}$ (explaining why `min_jumps` needs no `i > max_reach` check), integrated `fig:m10_jump_horizon`, and bridged to unsorted `min_interval_cover`. |
| `[M10]` | Integrated all 8 verbatim listings using unified `Interval`, aligned prose identifiers (`&Interval::end`, `{}` default `std::ranges::less`), and wrote whiteboard "Reading the tricky lines" notes for `5.1`–`5.8`. |
| `[M11]` | Overhauled 14 drills (`ex1`–`ex8` inline, `ex9`–`ex14` Practice Sheet) across all 6 modes: fixed `ex5` to `[1,2,3,4]` limit `5`; upgraded `ex4` to weighted leaf depth + $K$-ary zero-padding; `ex6` to stalled horizon + interval cover; `ex7` to weighted sweep-line + regret-heap; `ex9` to 4-way triage (noting strict `>` vs. `>=`); `ex11` to `acc = ropes[0]` minimal $N = 4$; `ex13` with `circular_tour_start` edge cases; `ex14` to fresh disk-buffer adjacent-swap derivation; aligned `sol:ex8` and `sol:ex12` (glossing DAG + `\modlink{m06}`/`\modlink{m07}`). |
| `[M12]` | Fixed Sec 3 naive descriptions (`Evaluate overlap depth at each start timestamp O(N^2)`, `Repeated min-pair scan O(N^2)`, separated Jump $O(N)$ vs. Cover $O(N \log N)$); widened Sec 7 `Time` column to `2.9cm`, updated `$O(1)^*$` $\to$ `$O(\log N)^*$`, justified all 14 rows; upgraded Sec 6 to structural diagnosis. |
| `[M13]` | Synced preamble verbatim with `canonical_preamble.tex`; prefixed all non-`sol:` labels with `m10_`; expanded `\idxterm` to 18 singular Title Case `makeindex`-safe entries; upgraded all cross-module links to `\modlink{mXX}{...}`; completed Section 8 Glossary; upgraded Section 9 URLs to `\url{https://...}`; guarded all Worked Examples with `\Needspace*{10\baselineskip}`; preserved all 8 historical Version History rows verbatim and appended `2026-12-23`. |
| `[E1]` | Added Sec `2.8` Regret Greedy (`[(5,5),(3,6),(3,6)] -> 2`), Ex `4.6`A (`[(4,5),(3,7),(2,7),(5,9),(2,9)] -> 3`), Ex `7` Part 2, and Listing `5.8` (`max_deadlined_jobs`). |
| `[E2]` | Added Sec `2.9` Adjacent-Swap Comparator Derivation (Smith's Rule, SPT, EDF max lateness, largest concatenation `a + b > b + a` + transitivity check), Ex `4.6`B, Ex `14` (disk-buffer derivation), and Listing `5.8`. |
| `[E3]` | Unified Four-Way Interval Family (`2.1`, `2.2`, `2.6`, Interval Triage Matrix in `2.2`, Listings `5.1`, `5.2`, `5.6`). |
| `[E4]` | Added Two-Pass Bidirectional Local Greedy (`[1,3,5,3,2,1] -> [1,2,4,3,2,1]`, sum `13`) with validity/minimality proof in Sec `3`. |
| `[E5]` | Integrated all 4 new verified TikZ diagrams (`fig:m10_interval_partitioning`, `fig:m10_huffman_trees`, `fig:m10_jump_horizon`, `fig:m10_gas_station_curve`) verbatim in their home subsections. |
| `[E6]` | Added "Greedy Across the Rest of the Book" Consumer Bridges in Sec `3` linking `\modlink{m07}{Module~07}`, `\modlink{m06}{Module~06}`, and `\modlink{m08}{Module~08}`. |

---

## 3. Newly Authored Calculations, Traces, Examples & Exercises for Stage-4 Python Audit

Every item below was independently pre-checked in Python during Stage 3B and is listed here for Stage-4 independent re-verification:

1. **Sec 1.1 Adjacent-Inversion SPT Check:** `[5, 2, 3]` completion sums `22` vs. `[2, 5, 3]` sum `19` (saving `3`).
2. **Sec 2.1 Interval Piercing Mini-Example:** Closed `[10, 16], [2, 8], [1, 6], [7, 12]` $\to$ `2` arrows (at `6`, `12`).
3. **Sec 2.2 Interval Merging Mini-Example:** `[1, 4), [2, 6), [6, 9), [11, 14)` $\to$ `[1, 9), [11, 14)`.
4. **Sec 2.4 Huffman 3-Symbol Prefix-Free Code:** `'A':5, 'B':3, 'C':2` $\to$ `5(1) + 3(2) + 2(2) = 15` bits.
5. **Sec 2.4 Exact $10^5$-Rope Overflow:** $N = 10^5$ ropes of length $10^5$ $\to$ final rope $10^{10}$, $31{,}072$ leaves at depth $16$ + $68{,}928$ at depth $17$ $\to$ exact merge cost `166,892,800,000`.
6. **Sec 2.4 $K$-ary Dummy-Zero Padding:** `[2, 3, 4, 5]` with $K = 3$ $\to$ pad `1` zero $\to$ cost `19` (vs. unpadded `23`).
7. **Sec 2.8 Regret-Heap Mini-Trace:** `[(5, 5), (3, 6), (3, 6)]` $\to$ `2` courses (evicts `5`).
8. **Sec 2.9 Smith's Rule & EDF Mini-Checks:** $a(w=10, t=2), b(w=1, t=5)$ $\to$ `27` vs. `75`; EDF `(t=3, D=6), (t=4, D=4)` $\to$ max lateness `1` vs. `3`.
9. **Sec 3 Two-Pass Bidirectional Local Greedy:** `[1, 3, 5, 3, 2, 1]` $\to$ `L = [1, 2, 3, 1, 1, 1]`, `B = [1, 1, 4, 3, 2, 1]`, `max = [1, 2, 4, 3, 2, 1]`, sum `13`.
10. **Worked Example 4.1:** (A) Half-open `[1,4), [0,6), [3,5), [4,7), [5,9), [7,10), [8,11)` $\to$ `3` (`[1,4), [4,7), [7,10)`); (B) Closed `[1,6], [2,8], [7,12], [10,16], [12,15]` $\to$ `2` pulses (`x = 6, 12`).
11. **Worked Example 4.2:** Half-open weighted `[0,10):4, [2,6):5, [6,12):6, [7,9):3, [10,15):7` $\to$ peak bandwidth `13` (with `-w` before `+w`), min rooms `3`, merged `[0, 15)`.
12. **Worked Example 4.3:** Rope merging `[4, 3, 2, 6, 8]` $\to$ min-heap `51` (linear `52`); leaf-depth check `2(3)+3(3)+4(2)+6(2)+8(2) = 51`.
13. **Worked Example 4.4:** (A) `min_jumps([2, 1, 3, 0, 2, 1, 1])` $\to$ `3`; (B) `min_interval_cover({[4,8],[0,3],[6,10],[2,5],[0,4],[7,10]}, 10)` $\to$ `3` (`[0,4], [4,8], [6,10]`).
14. **Worked Example 4.5:** `circular_tour_start([3,1,2,5,4], [2,4,3,2,3])` $\to$ deltas `[+1,-3,-1,+3,+1]`, `P = [0,1,-2,-3,0,1]`, `start = 3`, tanks `[0,3,4,5,2,1]`.
15. **Worked Example 4.6:** (A) `max_deadlined_jobs([(4,5),(3,7),(2,7),(5,9),(2,9)])` $\to$ `3` (evicts `4` then `5`); (B) Smith's Rule `A(3,2), B(5,4), C(2,1)` $\to$ order `C -> A -> B`, cost `46` (vs. `A -> C -> B` cost `47`).
16. **Updated Exercises & Solutions:**
    - `ex3` / `sol:ex3`: $W = 10 \to 50.0$, $W = 0 \to 15.0$.
    - `ex4` / `sol:ex4`: Binary `[1,2,3,4] -> 19`; $K = 3$ on `[1,2,3,4,5,6]` $\to$ `1` dummy zero, cost `34`.
    - `ex5` / `sol:ex5`: Boats `[1,2,3,4]` limit `5` $\to$ `2` boats (naive adjacent `3`).
    - `ex6` / `sol:ex6`: `min_jumps([2,1,0,4])` stalls at `i = 2` (`nullopt`); `min_interval_cover` on `[0,10]` with `[0,3],[2,7],[4,6],[6,10]` $\to$ `3`.
    - `ex7` / `sol:ex7`: Weighted sweep `[0,4):5, [2,6):4, [4,7):6` $\to$ peak `10`; `max_deadlined_jobs([(4,4),(2,5),(3,5)])` $\to$ `2`.
    - `ex11` / `sol:ex11`: Minimal $N = 4$ linear rope failure `[1,1,1,1]` (`9` vs. `8`) and `[2,2,3,3]` (`21` vs. `20`).
    - `ex13` / `sol:ex13`: `circular_tour_start([0,1],[5,0]) -> nullopt`; `circular_tour_start([3],[3]) -> 0`.
    - `ex14` / `sol:ex14`: Disk-buffer adjacent swap $(c, r) = (2,10), (4,8), (5,6)$ $\to$ descending $r - c$ (`8, 4, 1`) needs `12 GB` (reverse needs `19 GB`).

---

## 4. Pending `00.problem_solving_guide` Sync Queue (For Phase E5.2)

Append the following newly taught Module 10 signals to `00.problem_solving_guide.tex`'s Symptom-First Signal Index during Phase E5.2:

1. **Interval Piercing / Minimum Arrows:** `"minimum arrows / points to hit every closed interval"` $\to$ Sort closed $[s, f]$ by end $f_i$, shoot at $f_i$ on strict $s_i > x_{\text{arrow}}$ $\to$ `\modlink{m10}{Module~10}` (Sec 2.1).
2. **1D Weighted Sweep-Line & Interval Merging:** `"peak simultaneous bandwidth / load across windows"`, `"merge overlapping busy blocks"` $\to$ Sort $\pm w$ events (`-w` before `+w` on ties) or sort by start and extend `merged.back().end` $\to$ `\modlink{m10}{Module~10}` (Sec 2.2).
3. **K-ary Huffman / Multi-Way Merging:** `"merge K files/ropes at a time with additive cost"` $\to$ Pad dummy zeros until `(n - 1) % (k - 1) == 0` + min-heap $\to$ `\modlink{m10}{Module~10}` (Sec 2.4).
4. **Opposite-Direction Pairing ("Boats"):** `"minimum pairs / boats holding at most 2 items under cap L"` $\to$ Sort ascending + opposite-direction heavy+light two pointers $\to$ `\modlink{m10}{Module~10}` (Sec 2.5).
5. **Minimum Interval Cover of `[0, L]`:** `"fewest intervals / clips / cameras covering [0, L]"` $\to$ Sort by start $s_i$, greedily extend furthest end from `start <= covered` ($O(N \log N)$) $\to$ `\modlink{m10}{Module~10}` (Sec 2.6).
6. **Regret-Heap ("Undo Button") Greedy:** `"maximum courses / jobs before deadlines"`, `"minimum highway refueling stops"` $\to$ Sort by deadline / drive forward + max-heap eviction when over budget $\to$ `\modlink{m10}{Module~10}` (Sec 2.8).
7. **Adjacent-Swap Comparator Derivation:** `"minimize weighted completion time sum(w_i C_i)"`, `"minimize maximum lateness"`, `"largest concatenated integer"`, `"minimum initial disk/energy buffer"` $\to$ Derive pairwise swap comparator (Smith's Rule, EDF, `a + b > b + a`, descending `r_i - c_i`) and check transitivity $\to$ `\modlink{m10}{Module~10}` (Sec 2.9).
8. **Two-Pass Bidirectional Local Greedy:** `"higher rating than left or right neighbor must receive more"` $\to$ Independent left-to-right + right-to-left passes combined via `std::max` $\to$ `\modlink{m10}{Module~10}` (Sec 3).
