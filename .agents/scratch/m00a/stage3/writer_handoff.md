# Stage 3B Writer Handoff — `00.problem_solving_guide.tex` (`m00a`)

- **Updated Deliverable:** `learning_materials/00.problem_solving_guide.tex` (and compiled `learning_materials/00.problem_solving_guide.pdf`)
- **Pre-Handoff Verification:** `python3 learning_materials/verify_learning_materials.py learning_materials/00.problem_solving_guide.tex --strict-dir --pdf` $\to$ **PASS (0 errors, 0 warnings, 0 leftover auxiliary files)**
- **Diagrams Embedded Verbatim:** All 4 Stage-3A verified figures from `.agents/scratch/m00a/stage3/diagrams.tex` (`fig:m00a_input_router`, `fig:m00a_goal_opt`, `fig:m00a_goal_feas`, `fig:m00a_goal_count_query`) embedded byte-for-byte verbatim.
- **Label & `\idxterm` Hygiene:** All 16 non-`sol:` labels prefixed with `m00a_` (`sec:m00a_*`, `fig:m00a_*`); 14 singular Title Case, `makeindex`-safe `\idxterm{...}` hooks placed (`Big-O Notation`, `Amortized Time`, `Problem Triage Funnel`, `Input-Shape Router`, `Goal Decision Ladder`, `Monotonicity`, `Input Size Sieve`, `False Friend`, `Swap Argument`, `Residue-Class Periodicity`, `Multi-Module Composition`, `Symptom-First Signal Index`, `Module Registry`, `Complexity Reference`).
- **Print-Native & Platform-Agnostic Audit:** Zero platform names; zero interactivity phrasing outside the two `SKILL.md`-sanctioned carve-outs (Brilliant.org in Section 7 and immutable historical Version History rows); Version History converted to breakable `xltabular` preserving all 22 historical rows verbatim + 1 concise print-native `2027-01-02` row appended.

---

## 1. Five Clean-Slate Rewritten Zones (Rule 5)

1. **`prereqbox` (Front Matter):** Rewritten with tangible Big-O scale intuition ($1{,}000N$ vs. $N^2$ crossover at $N=1{,}000$, ripping a $1{,}000{,}000$-page phonebook in $20$ rips via $2^{20} = 1{,}048{,}576$), concrete Amortized Time piggy-bank/stack exit-coin analogy, 7 scannable Recurring Math Symbols with code equivalents (fixing `Six` $\to$ `Seven` and noting $0!=1$ and $i \ge 0$), and a 5-bullet **Triage Vocabulary for Steps 1–4** (`monotonic FFFTTT/TTTFFF`, `\oplus` XOR, `DAG`, `invertible & commutative`, `coprime`).
2. **Step 4 — False Friends (`sec:m00a_false_friends`):** Rewritten with surface-noun priming storytelling, a spacious 12-row breakable `xltabular` closing all 5 cold-problem stress tests, **The 10-Second Greedy Swap Test** (`[1, 3, 4]` target `6` vs. `[1, 4), [2, 3), [3, 5)`), **The 3-Element Torture Test** (`-5`, weight `100`, `?`, `k = 3, 4, 5`), and upgraded **Surface-Disguise Check** (including sparse coordinates $10^9$–$10^{18}$).
3. **Section 2 — Worked Cold-Start Triage Walkthroughs (`sec:m00a_walkthroughs`):** Rewritten as 4 authentic first-person inner monologues (tempting wrong hunch $\to$ tiny toy counterexample $\to$ pivot $\to$ 4-step confirmation):
   - **W1 (Wildcard Tiles):** $N \le 5{,}000$ general bound (with adversarial `'R'*(N-1)+'G'` explanation) + $N \le 2 \times 10^4$ divisor-variant bonus ($d(N) \le 80$, $\max N \cdot d(N) = 18{,}480 \times 80 \approx 1.48 \times 10^6$).
   - **W2 (Minimum Robot Speed):** Genuinely tests and kills exploding DP state `dp[pile][hours_left]` ($10^{14}$ states) promised by its subtitle, kills naive average on `[4, 4]` ($H=3$), and pivots to `FFFTTT` Binary Search on Answer.
   - **W3 (Live Department Budget Audits):** Kills static DFS/Prefix Sums, adopts Euler Tour (`m15`) as shape adapter + Two-BIT/Lazy SegTree (`m16`), showing $2^{18} = 262{,}144 \implies (4 \times 10^5) \times 18 \approx 7.2 \times 10^6$ ops.
   - **W4 (Shortest Subarray Sum $\ge S$ With Negatives):** Double-pivot trace killing Sliding Window (`m13`) on `[2, -1, 3]`, $S = 3$, killing Prefix+HashMap (`m04` alone) on inequalities, and tracing Prefix Sums + Increasing Deque (`m04`+`m11`) step-by-step on `P = [0, 2, 1, 4]`.
   - **Subsection 2.5 (`sec:m00a_compose`):** "How to Compose Two Modules (Shape Adapter + Core Engine)" + 8-row High-Frequency Multi-Module Pairings table.
4. **Section 6 — Glossary of Terms and Symbols (`sec:m00a_glossary`):** Rewritten into crisp, scannable plain-English entries with `\modlink` pointers, synced `(S, \star, e)` with `m16`, explicit $0! = 1$, "Stirling numbers of the second kind", "$O(1)$ amortized per element ($O(N)$ total)", and every missing acronym/symbol defined (`DAG`, `MST`, `CRT`, `KMP`, `SPF`, `PIE`, `LIS`, `LCS`, `TSP`, `PIP`, `CCW/CW`, `AABB`, `SAT`, `SAP`, `NGE/PGE/NSE/PSE`, `Abelian/monoid`, `d(N)`, `P(n,k)`, `R_{\max}`, `B_w, B_h`, `K_X`, `[L,R]` vs `[L,R)`).
5. **Back-Matter Solutions to Pen-and-Paper Exercises (`sol:ex1`–`sol:ex5`):** Rewritten with spoiler-free indented sub-items (`P1`–`P15`) showing seductive first hunch $\to$ 1-line counterexample $\to$ verified Funnel trace & arithmetic $\to$ winning `\modlink` + crisp 1-line `\trapnote{...}`.

---

## 2. Checklist Mapping (`[B1]`–`[B12]`, `[M1]`–`[M18]`, `[E1]`–`[E7]`)

### Blockers
- **`[B1]`** Scrubbed all 8 pre-existing interactivity hits + `L556` `"Jump straight to"`; verified 0 hits outside Brilliant.org & immutable historical Version History rows.
- **`[B2]`** Unified bidirectional monotonicity (`FFFTTT` for min AND `TTTFFF` for max) across `prereqbox`, Step 2 prose, Figures 2–3, Golden Rule 2, False Friends, Signal Index 3.5, Complexity Table, Glossary, and Ex 2 P4.
- **`[B3]`** Non-circular A4 (3-item swap / overflow-undo) and C4 (uniform items/cells) synced in Figures 2 & 4 and Step 2 coaching prose.
- **`[B4]`** Static non-invertible `min`/`max`/`gcd` routed to `\modlink{m16}{Mod.~16}` (SegTree / Sparse Table) across Figure 1 Row 4, Goal D1, Step 2 coaching prose, False Friends Row 10, and Signal Index 3.4.
- **`[B5]`** Goal D3 & False Friends Row 10 require commutative invertible combines (`+`, XOR) or range-add + range-sum for Fenwick BIT (`m16` + `m15`); non-invertible / non-commutative / range-assign / affine / non-invertible live subtrees route to D-Fallback (Segment Tree / Lazy).
- **`[B6]`** Walkthrough 1 tightened to $N \le 5{,}000$ ($2.5 \times 10^7$ ops) with adversarial `'R'*(N-1)+'G'` explanation + explicit $N \le 2 \times 10^4$ divisor-variant note ($d(N) \le 80$, $\max N \cdot d(N) \approx 1.48 \times 10^6$).
- **`[B7]`** SAP bound updated to $O(N \log N + K_X)$ across False Friends Row 12, Signal Index 3.7, Master Complexity Reference (split from Convex Hull), Glossary (`K_X`), and Ex 4 P12 (citing stacked horizontal bars $\Theta(N^2)$ trap $\to$ $Y$-SegTree `m16`).
- **`[B8]`** Negative-number `sum >= S` / bounded `[A, B]` routed to `m04` + `m11` (Prefix + Increasing Deque) across Figure 2 A3, False Friends Row 6, Walkthrough 4, Subsection 2.5, Signal Index 3.4, Complexity Reference, and Ex 5 P13.
- **`[B9]`** Goal A6 in Figure 2 + False Friends Row 8 + Signal Index 3.2/3.7 + Ex 5 P14 cleanly route Max-XOR Subset / Log-Trick (`m12`), Max-XOR Pair/Subarray (`m09`), and 2D Closest/Farthest Pair (`m17`).
- **`[B10]`** 3-way tie-breaker (Plain Greedy `m10` vs. Regret-Heap `m10+m14` vs. DP `m06` / Weighted Intervals `m06+m08`) implemented in Goal A4, Step 2 coaching, False Friends Row 4, Subsection 2.5, Signal Index 3.5, Complexity Table, and Ex 2 P5/P6.
- **`[B11]`** Figure 4 D1 includes both `Nearest walls / window max -> m11` and `Window median -> m14`; every `sol:ex1`–`sol:ex5` trace matches Figures 1–4 verbatim.
- **`[B12]`** Clean-Slate Rewrites #3 (4 first-person Walkthroughs, W2 DP state fixed) and #5 (indented spoiler-free Solutions) completed.

### Majors
- **`[M1]`** All non-`sol:` labels prefixed with `m00a_` (`sec:m00a_*`, `fig:m00a_*`); zero unresolved refs.
- **`[M2]`** 14 singular Title Case `\idxterm{...}` anchors placed; legacy duplicates/plurals removed.
- **`[M3]`** Preamble synced 100% with `canonical_preamble.tex` (`hyperref` loaded last after `tikz`, all beat macros + `formulabox`/`notationbox`/`lstset`, `\Needspace*{11\baselineskip}`, canonical `titlespacing` and Title Banner padding, `\small\tableofcontents`).
- **`[M4]`** All 4 rebuilt spacious TikZ figures from Stage 3A embedded verbatim.
- **`[M5]`** Consistent routing: Tree DP / Rerooting $\to$ `m15` (+ `m06`); Bitmask DP $\to$ `m06 + m12`; $O(N^3)$ Subarray Interval DP vs. $O(N \log N)$ Weighted Interval Scheduling clearly distinguished everywhere.
- **`[M6]`** Added 0-1 BFS, Multi-Source BFS, General DAG Topo DP, and Layered State Graph (`m07`) across Goal A1, False Friends Row 9, Signal Index 3.6, Registry, Complexity Reference, and Ex 3 P7.
- **`[M7]`** Added exact KMP divisibility guard (`N mod p == 0`, else `N`; `'aba'` counterexample $p=2 \nmid 3$) in False Friends Row 2, Signal Index 3.1, and Ex 3 P8.
- **`[M8]`** Added Rerooting Tree DP, Tree Diff Array + LCA, Binary Lifting Path Aggregates, Onion-Peeling Centers, and $2N$-Euler Tour + BIT (`m15`/`m16`) across Goal A5/D1/D3, False Friends Row 11, Signal Index 3.6, Registry, Complexity Reference, and Ex 4 P11.
- **`[M9]`** Added post-Step-4 `\modlink{m00b}{Module~00B}` handoff in Section 1 and synced Registry `00B` entry with E5.1.
- **`[M10]`** Fixed Size Sieve (`V <= 400` Floyd-Warshall, removed `"simple sieve"` from $O(N)$ $N \le 10^8$, added `m01/02/06/12` to $N \le 10^6$, distinguished 2D vs. Subarray Interval DP), added $N \le 40$ Meet-in-the-Middle, `std::bitset` $O(NW/64)$, 64-bit Miller--Rabin, Sparse Event Diff, Implicit SegTree, Harmonic Series note, constant factors, $T \cdot N$, and RAM rule ($10^7$ `int`s $\approx 40\text{ MB}$).
- **`[M11]`** Added 2–3 line Cluster Compasses under all 7 Signal Index clusters (`3.1`–`3.7`), rewrote jargon-on-jargon cells (especially `m16` & `3.7` Geometry), wrapped inline code tokens in `\mbox{\texttt{...}}`, and drained 100% of Section 4 Sync Queue.
- **`[M12]`** Added 3-bullet "How to Read This Sheet in 10 Seconds" frame, harmonized `;` vs. `/`, replaced raw `\newline` in Segmented Sieve with `\shortstack` + $R{-}L{+}1$ ($R \le 10^{12}\text{--}10^{14}$), fixed BS space, Diff Array, Backtracking, Coin Change, Double Hash, DSU/Kruskal, Fractional Knapsack, split LCA/BST and Hull/SAP, and added all synced flagship rows.
- **`[M13]`** Warm human mentorship voice throughout `overviewbox`, Section 1 opener, Step 1 "X-Raying the Story", Step 2 whiteboard gut-checks, Section 4 Registry orientation, and Section 7 Further Reading mentor notes.
- **`[M14]`** Fixed `Six` $\to$ `Seven` symbols, noted `i >= 0` on `i % k` and $1 \le p_i \le 10^9$ in W2, showed explicit arithmetic bridges ($2^{10} \approx 10^3$, $2^{20} = 1{,}048{,}576$, $2^{18} = 262{,}144$, $(4\times 10^5)\times 18 \approx 7.2 \times 10^6$, $\sqrt{10^{11}} \approx 3.16 \times 10^5$, $\binom{49}{7} = 85{,}900{,}584$).
- **`[M15]`** Clean-Slate Glossary defining every term, acronym, and symbol used in `00A`.
- **`[M16]`** Refreshed all Triage Practice drills into 5 cards (`ex1`–`ex5`, 15 disguised scenarios) with zero Walkthrough clones, zero textbook buzzword giveaways, and 17/17 module coverage.
- **`[M17]`** Converted Version History to breakable `xltabular` (no outer `center`, with `\endhead`/`\endfoot`), preserved all 22 historical rows verbatim, and appended `2027-01-02` row.
- **`[M18]`** Converted Further Reading sites to `\url{https://...}` and added Project Euler.

### Expansions
- **`[E1]`** Added "First 60 Seconds: Read the Prompt Like a Detective" box in Section 1.
- **`[E2]`** Added 5-bullet "Triage Vocabulary for Steps 1–4" in `prereqbox`.
- **`[E3]`** Added "Ops at Cap" column and $\log_2\log_2(10^7) \approx 4.5$ note in Step 3 Size Sieve.
- **`[E4]`** Added "The 10-Second Greedy Swap Test" and "The 3-Element Torture Test" boxes in Step 4.
- **`[E5]`** Added Walkthrough 4 (`m04`+`m11`) and Subsection 2.5 (8-row High-Frequency Multi-Module Pairings table).
- **`[E6]`** Added "How to Study This Compendium (3-Tier Learning Path)" box in Section 4.
- **`[E7]`** Added 5th Triage Drill card (`ex5`: Multi-Module & Hard Disguise Gauntlet).

---

## 3. Pending Sync Queue Drain Verification (`00B`, `m01`–`m17`)

- **`00B`:** Synced in Section 1 Handoff, Subsection 2.5 (Coord. Compression), and Section 4 Registry (full E5.1 C++23 coverage).
- **`m01`:** Stars & Bars (+ Slack / Gap / PIE caps), $O(k)$ / Lucas's Theorem, Factoradic $k$-th perm synced in 3.3, Registry, Complexity.
- **`m02`:** Prefix-Sum Mod-$K$ (negatives), Gen. Non-Coprime CRT, Linear/Batch Inverses, Horner Mod, Gen. Euler Power Tower, $p$-adic modular fractions synced in 3.2, Registry, Complexity.
- **`m03`:** Harmonic Divisor Sieve, Difference-Invariant & Prefix-Suffix GCD, Legendre's Formula, 12-Base 64-bit Miller--Rabin synced in 1.3, 3.2, Registry, Complexity.
- **`m04`:** Prefix+HashMap (`safe_mod` / `0 -> -1`), Sparse Event-Sweep Diff, 2D Diff Array, Prefix-Suffix Split, Harmonic Series bound synced in 1.3, 3.3, 3.4, Registry, Complexity.
- **`m05`:** Prefix-Slice Backtracking (`std::string_view`), In-Place Grid Word Search + `bool` early-exit, MRV Sudoku CSP, Combination Sum / $K$-Equal-Sum Buckets symmetry pruning, Branch-and-Bound synced in 3.3, Registry, Ex 1 P1.
- **`m06`:** Exact-Capacity 0/1 Knapsack, Binary-Split Bounded Knapsack, 2D Dominance Sort + Patience LIS, Prefix-Partition DP, $O(3^N)$ Submask / Push DP, $O(N \log N)$ Weighted Interval Scheduling, Kadane synced in 3.5, Registry, Complexity, Ex 2 P6.
- **`m07`:** Multi-Source BFS, 0-1 BFS, Layered State-Space Graph, DAG Topological DP synced in Fig 2 A1, 1.4, 3.6, Registry, Complexity, Ex 3 P7.
- **`m08`:** Exponential (Galloping) Search, Parametric Ratio BS, Unimodal / Ternary Search, Value-Space Counting BS synced in Fig 2 A2, 3.5, Registry, Complexity.
- **`m09`:** BS + Double Rolling Hash (LCP/lex/cyclic shift), Prefix XOR + Bitwise Trie, Augmented Flat Vector-Pool Trie, Forward+Reverse Hash / Manacher palindromes, KMP border chain / Prefix Automaton, Length-Bucketed Hash (Aho-Corasick note) synced in Fig 2 A6, 3.1, Registry, Complexity.
- **`m10`:** Interval Piercing, 1D Weighted Sweep-Line, $K$-ary Huffman, Heavy+Light 2-Ptr Boats, Min Interval Cover, Regret-Heap Greedy, Adjacent-Swap Comparators (Smith's Rule, EDF, `a+b>b+a`, $r_i-c_i$), Two-Pass Bidirectional Greedy synced in Fig 2 A4, 1.4, 3.5, Registry, Complexity, Ex 2 P5.
- **`m11`:** Trapping Rain Water horizontal layering, 2D Binary Maximal Rectangle, Availability-Guarded Stack, Circular $2N$ & Duplicate-Safe Visible People, Dual Monotonic Deques, Prefix+Increasing Deque (`sum >= S` & $[A,B]$ max), Mono-Queue DP Opt., Cartesian Tree Right-Spine, Window Median False-Friend contrast synced in Fig 2 A3, 1.4, W4, 3.4, Registry, Complexity, Ex 5 P13.
- **`m12`:** Prefix XOR+HashMap, 26-bit Presence/Parity Mask, AND/OR Suffix Log-Trick, Common Binary Prefix, Period-4 XOR, Linear XOR Basis ($\mathbb{F}_2$), Column Ledger with `std::bit_cast`, Binary Gray Code, SOS DP, `std::bitset<M>` word parallelism, Constraint Sieve bitmask splits synced in 1.3, Fig 2 A6, 1.4, 3.1, 3.2, Registry, Complexity, Ex 5 P14.
- **`m13`:** Complementary Inner Window ($N-K$) & Circular Wrap, Converging Bulk Pair Count (`ans += R - L`), Same-Direction Difference Window, Two-Sequence Merge / Lead-Lag, Floyd Phases 1–3 $10^{18}$ skip, Water Container vs. Trapping Water vs. Histogram contrast synced in 1.4, 3.2, 3.4, Registry, Complexity, Ex 5 P15.
- **`m14`:** Version-Stamped Lazy/Indexed Heaps, Cooldown FIFO / Threshold-Unlock / Regret Greedy, Disguised 2D $K$-Way Frontier, Generalized $|L|=K$ Two-Heap & Compacted Dual Lazy-Deletion Window Median synced in Fig 2 A4, Fig 4 D1/D2, 1.4, 3.6, Registry, Complexity, Ex 1 P2 & Ex 2 P5.
- **`m15`:** Rerooting Tree DP, Tree Difference Array + LCA, Binary Lifting Path Aggregates, Onion-Peeling Centers & 3-BFS Eccentricities, Length-$2N$ Entry/Exit Euler Tour + BIT synced in Fig 1 Row 6, Fig 2 A5, Fig 4 D1/D3, 1.4, 3.6, Registry, Complexity, Ex 4 P11.
- **`m16`:** Recursive SegTree Walk (`find_first`), Coord. Compression + Offline Sweep-Line BIT, Affine Lazy SegTree, Implicit Vector-Pool SegTree, 2D Fenwick Tree, Seam-Closure `MaxSubNode`, static non-invertible & Abelian BIT clarifications synced in Fig 1 Row 4, Fig 4 D1/D3/Fallback, 1.4, 3.4, Registry, Complexity, Ex 4 P10.
- **`m17`:** Two-Half-Plane Polar Sort, Clamped Projection / FOV / Mirror Bounce, Kay--Kajiya Ray--AABB Slabs, Shoelace + Pick's Theorem, Rotating Calipers, Closest Pair Sweep-Line, Rectangle Union Area, SAP $O(N \log N + K_X)$ refinement synced in Fig 2 A6, Fig 4 C2, 1.4, 3.7, Registry, Complexity, Ex 4 P12.

---

## 4. 17-Module Exercise Coverage & Numerical Verification Manifest (for Stage-4 Python Audit)

### 17/17 Winning Module Coverage (`ex1`–`ex5`, 15 Problems)
| Problem | Winning Module(s) | Funnel Route (Matches Figures 1–4 Verbatim) |
|---|---|---|
| Ex 1 P1 (Palindrome partition enumeration, $N=14$) | `m05` | Step 1 Row 1/5 $\to$ Goal C $\to$ C1 |
| Ex 1 P2 (Rolling $500$-sec latency median, $N=10^5$) | `m14` | Step 1 Row 3/7 $\to$ Goal D $\to$ D1 (Window median) |
| Ex 1 P3 (Prime serials in $[10^{11}, 10^{11}+10^6]$) | `m03` | Step 1 Row 2 $\to$ Goal C $\to$ C2 |
| Ex 2 P4 (Solar relay tower max min-distance, $N=10^5$) | `m08` | Step 1 Row 3/4 $\to$ Goal A $\to$ A2 (`TTTFFF`) |
| Ex 2 P5 (Maintenance jobs deadlines, max count, $N=10^5$) | `m10`, `m14` | Step 1 Row 3/7 $\to$ Goal A $\to$ A4 (Regret-Heap) |
| Ex 2 P6 (Project bids with unequal fees, $N=10^5$) | `m06`, `m08` | Step 1 Row 3 $\to$ Goal A $\to$ A4 NO $\to$ A5 |
| Ex 3 P7 (Rail switch `{0,1}` min flips, $N=10^5$) | `m07` | Step 1 Row 5 $\to$ Goal A $\to$ A1 (`{0,1}` 0-1 BFS) |
| Ex 3 P8 (Exact ASCII firmware byte period, $N=2\times 10^5$) | `m09` | Step 1 Row 1 $\to$ Goal B $\to$ B1 (Exact string) |
| Ex 3 P9 ($50$ identical shards, $8$ regions, $\ge 1$/region) | `m01`, `m02` | Step 1 Row 2 $\to$ Goal C $\to$ C4 |
| Ex 4 P10 (Live sensor overwrite + range `min`, $N=Q=10^5$) | `m16` | Step 1 Row 4 $\to$ Goal D $\to$ D1–D3 NO $\to$ D-Fallback |
| Ex 4 P11 (All-roots hop distance sum on tree, $N=2\times 10^5$) | `m15` | Step 1 Row 6 $\to$ Goal A $\to$ A5 (Trees / All-Roots) |
| Ex 4 P12 (2D AABB overlapping pairs, $N=10^5$) | `m17` | Step 1 Row 8 $\to$ Goal B $\to$ B4 |
| Ex 5 P13 (Max subarray profit, negatives, len $\in [A, B]$) | `m04`, `m11` | Step 1 Row 3/4 $\to$ Goal A $\to$ A3 (Bounded length) |
| Ex 5 P14 (Max XOR of any-size subset, $N=10^5$, 60-bit) | `m12` | Step 1 Row 2/4 $\to$ Goal A $\to$ A6 (Max-XOR Subset) |
| Ex 5 P15 (Count slices with exactly $K$ distinct IDs) | `m13` | Step 1 Row 3 $\to$ Goal C $\to$ C3 (Exact $K$ distinct) |

### Numerical Claims, Traces & Counterexamples for Stage-4 Python Verification
1. **Front Matter & Step 3 Size Sieve:**
   - $2^{10} = 1{,}024$, $2^{20} = 1{,}048{,}576$, $10! = 3{,}628{,}800$, $3^{15} = 14{,}348{,}907$, $20 \cdot 2^{20} = 20{,}971{,}520$, $400^3 = 64{,}000{,}000$, $5{,}000^2 = 25{,}000{,}000$, $\log_2\log_2(10^7) \approx 4.54$, $\sum_{d=1}^{10^6} \lfloor 10^6 / d \rfloor = 13{,}970{,}034 \approx 1.4 \times 10^7$.
2. **Step 4 Counterexamples:**
   - Coin Change `[1, 3, 4]` target `6`: greedy `4+1+1` (3 coins) vs. optimal `3+3` (2 coins).
   - KMP exact period guard on `'aba'`: $N=3$, $\pi = [0, 0, 1]$, $p = 3 - 1 = 2$, $3 \bmod 2 \ne 0 \implies$ exact period $= 3$.
3. **Walkthrough 1 (Wildcard Tiles):**
   - `R ? B R G ?` ($N=6$): feasibility for $k = 1..6$ is `[F, F, T, F, T, T]`; valid coloring for $k=3$ is `R G B R G B`.
   - Divisor bound for $N \le 20{,}000$: $\max d(N) = 80$, $\max N \cdot d(N) = 18{,}480 \times 80 = 1{,}478{,}400 \approx 1.48 \times 10^6$.
4. **Walkthrough 2 (Minimum Robot Speed):**
   - `[4, 4]`, $H=3$: naive average $\lceil 8/3 \rceil = 3$ requires $\lceil 4/3 \rceil + \lceil 4/3 \rceil = 4 > 3$ hours; true min speed $s = 4$ takes $2 \le 3$ hours.
   - $\lceil \log_2(10^9) \rceil = 30$.
5. **Walkthrough 3 (Live Department Budget Audits):**
   - $2^{18} = 262{,}144 > 2 \times 10^5$; $(2\times 10^5 + 2\times 10^5) \times 18 = 7.2 \times 10^6$.
6. **Walkthrough 4 (Shortest `sum >= S` With Negatives):**
   - `A = [2, -1, 3]`, $S = 3$: `P = [0, 2, 1, 4]`; naive Sliding Window stops at length `3`; Prefix + Increasing Deque trace yields length `1` (`[3]`).
7. **Exercises `ex1`–`ex5` Arithmetic & Counterexamples:**
   - Ex 1 P1: $N = 14 \implies 2^{14-1} = 8{,}192$ partitions, $N \cdot 2^N = 14 \times 16{,}384 = 229{,}376 \approx 2.3 \times 10^5$.
   - Ex 1 P3: $\sqrt{10^{11}} \approx 316{,}227.8 \approx 3.16 \times 10^5$.
   - Ex 2 P5: `[(t=10, d=10), (t=2, d=11), (t=2, d=11)]` $\to$ plain greedy gets `1` job, regret-heap gets `2` jobs.
   - Ex 2 P6: `[1, 4)` pay `1`, `[2, 6)` pay `100`, `[4, 7)` pay `1` $\to$ earliest-finish greedy earns `2`, optimal earns `100`.
   - Ex 3 P9: $\binom{50-8+8-1}{8-1} = \binom{49}{7} = 85{,}900{,}584 \pmod{10^9+7}$ (vs. unshifted trap $\binom{57}{7}$).
   - Ex 4 P11: Rerooting transition $\text{ans}[v] = \text{ans}[u] + (N - 2 \cdot \text{sub}[v])$.
   - Ex 5 P13: `[5, -1, 5]` with $[A, B] = [1, 2]$ $\to$ Kadane gives `9` (length 3, illegal), bounded max is `5` (length 1).
   - Ex 5 P14: `[1, 2, 4]` $\to$ best pair XOR is $4 \oplus 2 = 6$, best subset XOR is $1 \oplus 2 \oplus 4 = 7$.
   - Ex 5 P15: `[1, 2, 1]`, $K = 2$: $\text{atMost}(2) - \text{atMost}(1) = 6 - 3 = 3$ valid subarrays (`[1,2]`, `[2,1]`, `[1,2,1]`).
