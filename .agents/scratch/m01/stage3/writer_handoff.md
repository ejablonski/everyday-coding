# Stage 3B Writer Handoff: `m01` (`learning_materials/01.combinatorics_permutations.tex`)

## 1. Revision Brief Checklist Mapping (`[B1]`–`[B3]`, `[M1]`–`[M15]`, `[E1]`–`[E2]`)

| ID | Status | Summary of Implementation |
| --- | --- | --- |
| `[B1]` | DONE | Clean-slate rewrote **Section 4 (Worked Examples)** with 6 genuinely disguised cold-start problems (Launch-Readiness Committee, Secret Santa $D_4$/partial derangement, Capped Cache Allocation Stars & Bars + PIE, 4-Key BSTs, Cron-Job Non-Coprime PIE, 4-Building Skyline DP), each narrated with a mentor's inner monologue (naive trap $\to$ diagnosis $\to$ solution $\to$ sanity check) and `\Needspace*{7\baselineskip}`. |
| `[B2]` | DONE | Clean-slate rewrote **Section 3 (Combinatorial DP)** with blank-whiteboard state-design inner monologue (Sec 3.1), dedicated subsections for all 4 canonical transitions (Secs 3.2–3.5), embedded `fig:m01_stirling1_insertion` verbatim, full base cases for $c(n, k)$ ($dp[0][0]=1$, $dp[n][0]=0$ for $n>0$, $dp[0][k]=0$ for $k>0$, $dp[n][k]=0$ for $k>n$), 2-sentence plain-English definition + $n=3$ example of **disjoint cycles** + 3-line visual bijection to visible sticks, and explicit $O(N^2)$ time / $O(N)$ space for Catalan DP. |
| `[B3]` | DONE | Eliminated modular division dissonance in **Sec 5.3**: derived $((i+1)!)^{-1}\cdot(i+1)\equiv(i!)^{-1}\pmod M$ purely by multiplying both sides by $i!$, verified numerically at $M=7, i=2$ ($6\cdot 3 \equiv 4$, $2!\cdot 4 = 8 \equiv 1 \pmod 7$), and glossed $M \nmid N!$ as "$M$ does not divide $N!$". |
| `[M1]` | DONE | Consolidated legacy Secs 2 & 3 into **Section 2: Permutations, Combinations, and Advanced Counting** (Secs 2.1–2.12), yielding the canonical **Front Matter + 9 Numbered Sections + 3 Unnumbered Back-Matter Sections**. Updated all internal section references. |
| `[M2]` | DONE | Synced preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\whybeat`, `hyperref` after `graphicx`/`tikz`, full `lstset` keyword lists). Removed duplicate `2026-11-29` Version History row, appended concise print-native `2026-12-11` row, wrapped all 4 Further Reading URLs in `\url{https://...}`, changed `"jump to"` to `"turn to"`, and added `(for integers a >= 0, b >= 1)` to `(a + b - 1) / b`. |
| `[M3]` | DONE | Embedded all 5 verified figures from `stage3/diagrams.tex` **verbatim** (`fig:m01_factoradic_blocks`, `fig:m01_pascal_grid_duality`, `fig:m01_stars_and_bars`, `fig:m01_catalan_dyck`, `fig:m01_stirling1_insertion`) and updated all `\ref{fig:m01_*}` citations. |
| `[M4]` | DONE | Singularized and expanded `\idxterm` tags to **19** Title Case, singular, max 2-level, `makeindex`-safe entries (`Pigeonhole Principle`, `Complementary Counting`, `Multiset Permutation`, `Derangement`, `Circular Permutation`, `Factoradic`, `Binomial Coefficient`, `Pascal's Triangle`, `Lattice Path`, `Binomial Theorem`, `Stars and Bars`, `Inclusion-Exclusion Principle`, `Catalan Number`, `Stirling Number!Second Kind`, `Bell Number`, `Combinatorial Dynamic Programming`, `Stirling Number!First Kind`, `Lucas Theorem`, `Integer Partition`). Populated **Section 8 (Glossary)** with all missing core concepts and mathematical symbols. |
| `[M5]` | DONE | Separated stacked boxes in Stars & Bars and throughout Section 2 with airy narrative bridges; widened Section 7 Complexity Table `Time` column to `p{2.6cm}` (col 1 `p{4.2cm}`) and standardized `prime~$M$`. |
| `[M6]` | DONE | Rewrote `overviewbox` with a punchy curiosity hook (`MISSISSIPPI`, $1{,}000{,}000$-th permutation, coat-check $e$); broke formulaic cadence across Secs 1–2; placed `\examplebeat` before `formulabox` in Sec 1.1; glossed `composite`, `\gcd`, `\operatorname{lcm}`, `\equiv`, `\pmod M`, `\bigcup`, `\bigcap`; replaced `equivalence classes` with "non-empty clusters"; spelled out `Memory Limit Exceeded (MLE)`. |
| `[M7]` | DONE | Clean-slate rewrote **Section 1**: Sec 1.1 hooked with 3-digit even distinct-digit puzzle ($72+256=328$) teaching most-constrained-first + fixed Rule of Product wording (*for every outcome* of step $A$); Sec 1.2 hooked with dark-room socks, added $n\ge 0, m\ge 1$ & 1-sentence contradiction proof, and walked through disguised subarray-sum-divisible-by-$n$ puzzle on `[2,5,1,6]`; Sec 1.3 showed ugly 7-case direct count ($81+72+72+9+9+8+1=252$) before flipping to $900-648=252$. |
| `[M8]` | DONE | Elevated Permutations subsections (Secs 2.1–2.5): folded Repetition ($n^k$) into Sec 2.1 with $3^4$ vs. $4^3$ diagnostic + added Adjacency Constraints (super-block gluing $48$, gap insertion $72$, sum $120$); gave Derangements a $1/e$ curiosity pause, standardized coat-check wording, added $n\ge 2$ and Partial Derangements ($\binom{n}{k}D_{n-k}$); motivated Circular/Bracelets via lazy Susan + **distinct** precondition + Burnside caveat; elevated Factoradic with base-10 comparison, $n\ge 1$, telescoping sum $\sum_{i=0}^{n-1} i\cdot i! = n!-1$, `fig:m01_factoradic_blocks`, and Permutation Ranking (`3142` $\to 13$). |
| `[M9]` | DONE | Clean-slate rewrote Binomial Identities (Sec 2.6) as **Combinatorial Story Proofs** (including combinatorial proof + telescoping trace for Hockey-Stick with $n \ge r \ge 0$, plus iterative $\prod_{i=1}^{r}\frac{n-r+i}{i}$); unified Pascal's Triangle & Manhattan Lattice Paths (Sec 2.7, deleting redundant stub) with $(r,c)\to$ row $r+c$, col $r$ bridge and waypoint/avoidance counting; deepened Binomial Theorem (Sec 2.8, $n\ge 0$) with even-vs-odd subset parity ($2^{n-1}$). |
| `[M10]` | DONE | Deepened Stars & Bars (Sec 2.9: scoops/non-decreasing sequences, dedicated lower-bound trace + $n'<0\implies 0$, slack-variable inequalities $\binom{n+k}{k}$, gap/spacer method $\binom{n-k+1}{k}$ & min gap $d$, upper-bounds preview); PIE (Sec 2.10: $A_d$ upfront, $n\ge 1$ & $m=0$ case, Derangements $D_n$ derivation via PIE, non-coprime $\operatorname{lcm}$ watchout, Bitmask PIE walkthrough + 7-mask table); Catalan (Sec 2.11: curiosity hook, 2-line Reflection coordinate cancellation, $n\ge 1$ & $C_0=1$, BST root-split cold trace); Stirling & Bell (Sec 2.12: $n\ge 1, k\ge 1$, rhyme-scheme Bell hook + $B_{n+1}=\sum\binom{n}{k}B_k$, surjections labeled vs. unlabeled + PIE closed form $k!S(n,k)=\sum_{j=0}^{k}(-1)^j\binom{k}{j}(k-j)^n$). |
| `[M11]` | DONE | Clean-slate rewrote **Section 5** prose wrappers with whiteboard traces (`next_permutation` pivot-swap-reverse on `[1,3,4,2]`, `buildPascalTriangle` wrap-around, `Combinatorics` backward sweep, `combine(4,3)` pruning bound, `kthPermutation`/`permutationRank` indexing parity, `nCkExact` GCD cancellation, `countDivisiblePIE` overflow-safe LCM guard). |
| `[M12]`–`[M13]` | DONE | Embedded all **8** verified C++23 listings from `stage3/sec5_code.tex` **verbatim** (`generateAllUniquePermutations`, `buildPascalTriangle`, `Combinatorics`, `CombinationGenerator`, `kthPermutation`/`permutationRank`, `countDerangements`, `nCkExact`/`nCkLargeNModPrime`, `countDivisiblePIE`). |
| `[M14]` | DONE | Updated complexity bounds ($O(N+\log M)$ factorial precompute, $O(k)$ amortized up to $O(N!)\to O(N^2)$ for $k$-th perm, $O(k)$ aux excl. output for combinations, Bitmask vs. DFS PIE, $O(k+\log M)$ huge-$N$ $\binom{n}{k}$, $O(N^2)/O(N)$ Catalan DP); added $N \ge 10^9/10^{18}$ tier to Sec 6 Triage; expanded Sec 7 into a complete **$2\times 2$ Items vs. Bins (Twelvefold Way)** matrix with **Integer Partitions** $p(n,k)=p(n-1,k-1)+p(n-k,k)$. |
| `[M15]` | DONE | Upgraded Exercises 4, 5, 6, and 12 (and updated matching `\label{sol:exN}` + `\trapnote` entries): Ex 4 Part 2 $\to$ inequality $x_1+x_2+x_3\le 10$ ($286$); Ex 5 $\to$ non-coprime `4, 6, 9` on `[1, 100]` ($39$ and $61$); Ex 6 $\to$ disguised Catalan \$5/\$10 ticket booth ($C_4=14$); Ex 12 $\to$ Secret Santa story ($D_5=44$, $44/120\approx 0.3667$) + Part 2 exactly $1$ fixed point ($\binom{5}{1}D_4=45$). |
| `[E1]` | DONE | Added **Lucas's Theorem** (`formulabox` + numeric examples $\binom{12}{7}\equiv 2\pmod 5$ and $\binom{10}{3}\equiv 0\pmod 5$) in Sec 5.3. |
| `[E2]` | DONE | Added **"Same Math, Different Disguise" Translation Clinic** (3 cold-start problems) in Sec 6 right before the Keyword-to-Tool Lookup Table. |

---

## 2. Clean-Slate Rewritten Sections
- **Front Matter:** `overviewbox` and updated `prereqbox` cross-references/glosses.
- **Section 1 (Foundations of Counting):** Sec 1.1, Sec 1.2, Sec 1.3.
- **Section 2 (Permutations, Combinations, and Advanced Counting):** Sec 2.1, Sec 2.3, Sec 2.4, Sec 2.5, Sec 2.6, Sec 2.7, Sec 2.8, Sec 2.9, Sec 2.10, Sec 2.11, Sec 2.12.
- **Section 3 (Key Algorithmic Patterns: Combinatorial DP):** Full clean-slate rewrite (Secs 3.1–3.5).
- **Section 4 (Worked Examples):** Full clean-slate rewrite (Examples 4.1–4.6).
- **Section 5 (C++23 Implementations):** Full clean-slate rewrite of all 8 prose wrappers + Lucas's Theorem.
- **Sections 6, 7, 8, 9 & Back Matter:** Translation Clinic, Twelvefold Way matrix, Complexity Table, expanded Glossary, `\url{...}` links, upgraded Exercises 4/5/6/12 & Solutions.

---

## 3. Newly Added / Modified Numerical Calculations, Formulas & Exercise Answers (for Stage-4 Python Audit)

1. **Sec 1.1 (3-digit even numbers with distinct digits):**
   - Units $= 0$: $9 \times 8 \times 1 = 72$.
   - Units $\in \{2, 4, 6, 8\}$: $8 \times 8 \times 4 = 256$.
   - Total $= 72 + 256 = 328$.
2. **Sec 1.2 (Pigeonhole subarray sum divisible by $n$):**
   - Array $a = [2, 5, 1, 6]$, $n = 4$: prefix sums $[0, 2, 7, 8, 14] \bmod 4 = [0, 2, 3, 0, 2]$; `[2, 5, 1]` sums to $8$, `[5, 1, 6]` sums to $12$.
3. **Sec 1.3 (Direct casework for 3-digit numbers with $\ge 1$ digit `7`):**
   - One `7`: $81 + 72 + 72 = 225$; Two `7`s: $9 + 9 + 8 = 26$; Three `7`s: $1$; Total $= 252 = 900 - 648$.
4. **Sec 2.1 (Repetition & Adjacency):**
   - 4 distinct jobs to 3 servers $= 3^4 = 81$ (vs. $4^3 = 64$).
   - 5 friends, Alice & Bob together: $4! \times 2! = 48$; apart: $3! \times P(4, 2) = 6 \times 12 = 72$; sum $48 + 72 = 120 = 5!$.
5. **Sec 2.3 (Partial Derangements for $n = 4$):**
   - $\sum_{k=0}^4 \binom{4}{k} D_{4-k} = 1(9) + 4(2) + 6(1) + 4(0) + 1(1) = 9 + 8 + 6 + 0 + 1 = 24 = 4!$.
6. **Sec 2.5 (Factoradic telescoping & Ranking):**
   - $\sum_{i=0}^{3} i \cdot i! = 0 + 1 + 4 + 18 = 23 = 4! - 1$.
   - `permutationRank([3, 1, 4, 2])`: $2(3!) + 0(2!) + 1(1!) + 0(0!) = 12 + 0 + 1 + 0 = 13$.
7. **Sec 2.7 (Manhattan Lattice Path avoidance):**
   - $(0,0) \to (3,2)$ avoiding $(1,1)$: $\binom{5}{3} - \binom{2}{1}\binom{3}{2} = 10 - 2 \times 3 = 4$.
8. **Sec 2.9 (Stars & Bars disguises):**
   - 4 scoops from 3 flavors: $\binom{4+3-1}{2} = \binom{6}{2} = 15$.
   - $x_1+x_2+x_3=10$ with $x_1\ge 2, x_2\ge 1, x_3\ge 1$: $\binom{6+3-1}{2} = \binom{8}{2} = 28$.
   - Non-adjacent $k=3$ from $n=6$: $\binom{6-3+1}{3} = \binom{4}{3} = 4$.
9. **Sec 2.10 (PIE Derangements & Bitmask table):**
   - $D_4 = 24(1 - 1 + 1/2 - 1/6 + 1/24) = 9$.
   - Bitmask PIE on $[1, 60]$ for $\{2, 3, 5\}$: $+30+20-10+12-6-4+2 = 44$.
10. **Sec 2.12 (Bell recurrence & Surjection PIE):**
    - $B_4 = \binom{3}{0}B_0 + \binom{3}{1}B_1 + \binom{3}{2}B_2 + \binom{3}{3}B_3 = 1 + 3 + 6 + 5 = 15$.
    - Surjections $n=4, k=2$: $\binom{2}{0}2^4 - \binom{2}{1}1^4 + \binom{2}{2}0^4 = 16 - 2 = 14 = 2!\,S(4, 2)$.
11. **Sec 4 (Worked Examples 4.1–4.6):**
    - Ex 4.1: $\binom{13}{5} - \binom{8}{5} - \binom{5}{1}\binom{8}{4} = 1287 - 56 - 350 = 881$; direct sum $560 + 280 + 40 + 1 = 881$.
    - Ex 4.2: $D_4 = 9$; $\binom{5}{1}D_4 = 45$.
    - Ex 4.3: $x_1+x_2+x_3=10,\; 0\le x_i\le 4$: $\binom{12}{2} - 3\binom{7}{2} + 3\binom{2}{2} = 66 - 63 + 3 = 6$.
    - Ex 4.4: $C_4 = 5 + 2 + 2 + 5 = 14 = \frac{1}{5}\binom{8}{4}$.
    - Ex 4.5: $[1, 120]$ div by $4, 6,$ or $9$: $(30+20+13) - (10+3+6) + 3 = 63 - 19 + 3 = 47$ (quiet $= 73$).
    - Ex 4.6: $c(4, 2) = 2 + 3(3) = 11$; row sum $6 + 11 + 6 + 1 = 24$.
12. **Sec 5.3 (Modular inverse check & Lucas's Theorem):**
    - $M=7, i=2$: $(3!)^{-1}\equiv 6\pmod 7$; $6\cdot 3 \equiv 4\pmod 7$; $2!\cdot 4 = 8 \equiv 1\pmod 7$.
    - $\binom{12}{7}\bmod 5$: $12=(22)_5, 7=(12)_5 \implies \binom{2}{1}\binom{2}{2} = 2 \pmod 5$ (exact $792 \equiv 2\pmod 5$).
    - $\binom{10}{3}\bmod 5$: $10=(20)_5, 3=(03)_5 \implies \binom{2}{0}\binom{0}{3} = 0 \pmod 5$ (exact $120 \equiv 0\pmod 5$).
13. **Sec 7 (Integer partitions):** $p(5, 2) = 2$ ($4+1$ and $3+2$).
14. **Upgraded Exercises:**
    - **Ex 4:** Part 1 $= \binom{11}{2} = 55$; Part 2 ($x_1+x_2+x_3\le 10$) $= \binom{13}{3} = 286$.
    - **Ex 5:** $[1, 100]$ div by $4, 6, 9$: $(25+16+11) - (8+2+5) + 2 = 52 - 15 + 2 = 39$; none $= 61$.
    - **Ex 6:** Change-free \$5/\$10 booth ($n=4$): $C_4 = 14 = \binom{8}{4} - \binom{8}{3} = 70 - 56 = \frac{1}{5}\binom{8}{4}$.
    - **Ex 12:** Part 1: $D_5 = 44$, $44/120 = 11/30 \approx 0.3667$; Part 2: $\binom{5}{1}D_4 = 45$.

---

## 4. Pending `00.problem_solving_guide.tex` Sync Queue (for Phase E5.2)

Append these four signal entries to the Symptom-First Problem Signal Index in `00.problem_solving_guide.tex` during Phase E5.2 (not edited directly here):
- `"distribute identical items with max cap u per bin"` $\to$ Stars & Bars + PIE (`Mod. 01`)
- `"choose k non-adjacent elements from n"` $\to$ Gap / Spacer Method $\binom{n-k+1}{k}$ (`Mod. 01`)
- `"non-negative sum <= n"` $\to$ Slack-Variable Stars & Bars $\binom{n+k}{k}$ (`Mod. 01`)
- `"C(n, k) mod p with n <= 10^12, small k"` $\to$ $O(k)$ modular product / Lucas's Theorem (`Mod. 01`)
