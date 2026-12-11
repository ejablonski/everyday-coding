# Revision Brief: `m01` — `learning_materials/01.combinatorics_permutations.tex` (E2.1)

**Triage Policy:** Every `[BLOCKER]` (3) and `[MAJOR]` (all deduplicated from Personas 1–5) is **accepted**. All high-value `[EXPANSION]` proposals are **accepted** under Editorial Charter Rule 4 (zero numeric page/subsection caps). Pre-rewrite Python audit confirmed **42/42 PASS** on baseline arithmetic (`pre_python_audit.md`).

- **C++ Work Needed (Stage 3A `cpp-engineer`):** `YES`
- **Diagram Work Needed (Stage 3A `diagram-artist`):** `YES`

---

## 1. Clean-Slate Rewrite Scope (Rule 5 — Scrap Weak Prose, Preserve Canonical Shell)

Preserve the canonical LaTeX visual shell, `tcolorbox` hierarchy, good diagrams (upgraded/prefixed by `diagram-artist`), `\modlink`/`\idxterm` conventions, and immutable historical Version History rows (removing only the accidental verbatim duplicate `2026-11-29` row). **Scrap legacy prose and rewrite fresh from a blank whiteboard** in:
1. **Section 1 (Foundations of Counting):** Sec 1.1 (Rule of Product/Sum), Sec 1.2 (Pigeonhole Principle), Sec 1.3 (Complementary Counting).
2. **Section 2 (Consolidated Permutations, Combinations & Advanced Counting):** Especially Binomial Identities (Combinatorial Story Proofs), unified Pascal's Triangle & Manhattan Lattice Paths (replacing redundant Sec 3.8 stub), Binomial Theorem, Stars & Bars extensions, PIE (deriving Derangements + Bitmask PIE), Catalan disguises, and Stirling/Bell/Surjections. Break systemic box fatigue (`\painbeat -> \ahabeat -> \examplebeat -> formulabox -> watchoutbox`) across all subsections.
3. **Section 3 (Key Algorithmic Patterns: Combinatorial DP — legacy Sec 4):** Full clean-slate rewrite with state-design inner monologue, extremal insertion trace, and full base cases.
4. **Section 4 (Worked Examples — legacy Sec 5):** Full clean-slate rewrite with 6 genuinely disguised cold-start problems narrated with a mentor's inner monologue (zero duplicates of Section 2).
5. **Section 5 (C++23 Implementations — legacy Sec 6) Prose Wrappers:** Replace 1–2 sentence code-dump wrappers with concise whiteboard traces before each listing, integrated verbatim with `stage3/sec5_code.tex`.

---

## 2. Stage 3A — C++23 Worklist (for `cpp-engineer` -> `stage3/sec5_code.tex`)

All standalone listings MUST include explicit `#include` headers (including `#include <cstddef>` wherever `std::size_t` / `std::ptrdiff_t` is used), zero `using namespace std`, `[[nodiscard]]`, zero signed UB / intermediate multiplication overflow, and pass live runtime unit tests under `g++ -std=c++23 -Wall -Wextra -Werror`.

- **`[M12]` Harden Existing Section 5 Standalone Listings:**
  1. **`generateAllUniquePermutations` (Sec 5.1):** Keep clean `std::ranges::sort` + `std::ranges::next_permutation` template; verify empty/singleton/duplicate edge cases.
  2. **`buildPascalTriangle` (Sec 5.2):** Add `#include <cstddef>`; guard/use safe modular addition (`int64_t s = dp[i-1][j-1] + dp[i-1][j]; if (s >= mod) s -= mod;`) or document `mod <= 3'000'000'000` so addition never overflows `int64_t`; handle `n == 0` cleanly.
  3. **`Combinatorics` class (Sec 5.3):**
     - Fix signed overflow UB in `catalan(int n)`: check `n < 0 || n > max_n_ / 2` (NOT `2 * n > max_n_`).
     - Validate/document precondition `0 <= max_n_ < mod_` and prime `mod_ <= 3'037'000'499` (preventing silent zeroed `inv_fact_` and `int64_t` multiplication overflow).
     - Expose `[[nodiscard]] std::int64_t fact(int n) const` and `[[nodiscard]] std::int64_t invFact(int n) const` getters (with bounds checks) so readers can compute modular multiset/multinomial coefficients directly.
     - Keep `nCk`, `nPk`, `catalan` (with concise comment explaining wrap-around subtraction `(valid % mod_ + mod_) % mod_`), and `power` (with comment noting binary exponentiation in $O(\log M)$). Add `#include <cstddef>`.
  4. **`CombinationGenerator` (Sec 5.4):** Add `#include <cstddef>`, use `std::ssize(current)` consistently (fix `static_cast<int>(current.size())` mismatch), preserve `i <= n - need + 1` pruning bound.
  5. **`getPermutation` / Factoradic Unranking (Sec 5.5):** Upgrade from single-digit ASCII `std::string` (`n <= 9`) to `[[nodiscard]] std::vector<int> kthPermutation(int n, std::int64_t k)` supporting **`1 <= n <= 20`** (1-indexed `k` in `[1, n!]`, or cleanly documented 0-indexed `k` in `[0, n! - 1]` — choose 0-indexed or 1-indexed explicitly and document in comments so `prose-writer` maintains 100% parity; 1-indexed `k` matching legacy `getPermutation(4, 14) -> {3, 1, 4, 2}` is very intuitive). Also include a small companion `permutationRank(std::span<const int> perm)` (or `const std::vector<int>&`) returning 0-based rank in `[0, n! - 1]` for $1 \le n \le 20$ if clean! Add `#include <cstddef>`.
  6. **`countDerangements` (Sec 5.6):** Add `#include <cstddef>`; use safe modular arithmetic (`mod <= 3'000'000'000` documented; no intermediate overflow) and handle `n == 0 -> 1`, `n == 1 -> 0`.
- **`[M13]` Add Two New Standalone Section 5 Listings (Closing Complexity Table & `00A` Routing Gaps):**
  7. **Single-Query Exact & Huge-$N$ Modular $\binom{n}{k}$ (Sec 5.7):**
     - `[[nodiscard]] std::int64_t nCkExact(int n, int k)` in $O(\min(k, n-k))$ time, $O(1)$ space using `std::gcd` cancellation before multiplication (exact without overflow whenever the final result fits in `int64_t`, e.g., all $n \le 60$).
     - `[[nodiscard]] std::int64_t nCkLargeNModPrime(std::int64_t n, int k, std::int64_t mod)` in $O(k + \log \text{mod})$ time for huge $n \le 10^{12}$ and small $k$ (prime `mod > k`), computing $\prod_{i=0}^{k-1} ((n - i) \bmod p) \cdot (k!)^{-1} \bmod p$.
  8. **Overflow-Safe Bitmask PIE for Divisibility (Sec 5.8):**
     - `[[nodiscard]] std::int64_t countDivisiblePIE(std::int64_t limit, const std::vector<std::int64_t>& divisors)` for $m \le 20$ divisors and `limit <= 1e18`, using `std::popcount` for inclusion/exclusion sign, `std::gcd`, and the overflow-safe LCM short-circuit `if (lcm > limit / (d / g)) { overflow = true; break; }` (handling non-coprime divisors and `d <= 0` safely).

---

## 3. Stage 3A — Diagram Worklist (for `diagram-artist` -> `stage3/diagrams.tex`)

All figures MUST use `canonical_preamble.tex` colors/styles (red strictly for pruned/error/conflict states), zero double-scaling, active book TikZ libraries only (`arrows.meta,positioning,decorations.pathreplacing`), module-prefixed labels `fig:m01_*`, and visual PNG inspection.

- **`[M3a]` Fix & Prefix Existing 3 Figures:**
  1. `fig:pascal_grid_duality` $\to$ `\label{fig:m01_pascal_grid_duality}` (preserve clean layout; verify no collisions).
  2. `fig:stars_and_bars` $\to$ `\label{fig:m01_stars_and_bars}` (preserve clean layout; verify no collisions).
  3. `fig:catalan_dyck` $\to$ `\label{fig:m01_catalan_dyck}`: **Fix right-panel label crowding** — anchor `$(2,4)$` directly above its blue endpoint `(10.21, 3.07)`, move `$y = x + 1$` along the upper-left segment of the dashed barrier with clean offset, and shift the right-hand annotation block / `$(3,3)$` label so there is zero crowding.
- **`[M3b]` Create 2 New Page-Wide Pedagogical TikZ Diagrams:**
  4. **`\label{fig:m01_factoradic_blocks}` (for Sec 2.5 Factoradic):** Page-wide visual showing the $4! = 24$ permutations of $\{1,2,3,4\}$ partitioned into $3! = 6$ blocks, zooming into Block `2` (`[12..17]`, first digit `3`), then $2! = 2$ sub-blocks (`[12..13]`, second digit `1`), then $1! = 1$ sub-block (`13`, digits `4, 2`) landing directly on $k = 13 \to \texttt{3142}$.
  5. **`\label{fig:m01_stirling1_insertion}` (for Sec 3 Combinatorial DP):** Compact page-wide visual showing an existing 3-stick arrangement `[2, 4, 3]` (2 visible from left) and the 4 insertion slots for the shortest stick `1`: inserting into the **front slot** (`+1` visible, `1` choice $\to dp[n-1][k-1]$) vs. the **$n-1 = 3$ interior/trailing slots** (hidden behind a taller stick, `+0` visible $\to (n-1)\cdot dp[n-1][k]$).

---

## 4. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (for `prose-writer`)

### Blockers
- **`[B1]` Clean-Slate Rewrite of Section 4 (Worked Examples, legacy Sec 5):** Write 6 genuinely disguised cold-start problems narrated with a mentor's inner monologue (wrong turn $\to$ structural diagnosis $\to$ clean solution $\to$ sanity check):
  1. Complementary counting with overlapping constraints (e.g., committee with $\ge 2$ women, or 3-digit codes with forbidden patterns).
  2. Derangements via PIE ($D_4 = 9$) + partial derangements ($\binom{5}{1} D_4 = 45$ or similar), fulfilling the Sec 2.3 promise.
  3. Upper-bounded Stars & Bars + PIE ($x_1 + x_2 + x_3 = 10,\; 0 \le x_i \le 4 \implies 6$).
  4. Disguised Catalan ($C_4 = 14$ via BST root-split or ballot/ticket-booth mapping).
  5. Non-coprime divisibility PIE (e.g., integers in $[1, 120]$ divisible by $4, 6,$ or $9$, highlighting $\operatorname{lcm}$ vs. product).
  6. Unsigned Stirling 1st kind extremal insertion ($c(4, 2) = 11$ visible sticks).
  Use `\Needspace*{7\baselineskip}` before short examples so no example orphans Step 1 at a page bottom.
- **`[B2]` Clean-Slate Rewrite of Section 3 (Combinatorial DP, legacy Sec 4):** Replace compressed formula bullets with full whiteboard mini-arcs for each canonical pattern, teaching how to invent DP states on a blank sheet, embedding `fig:m01_stirling1_insertion`, giving a 2-sentence plain-English definition + $n=3$ example of **disjoint cycles**, listing all base cases for unsigned Stirling 1st kind ($dp[0][0]=1$, $dp[n][0]=0$ for $n>0$, $dp[0][k]=0$ for $k>0$, $dp[n][k]=0$ for $k>n$), and stating $O(N^2)$ time / $O(N)$ space for Catalan DP.
- **`[B3]` Eliminate Modular Division Dissonance & Gloss $M \nmid N!$:** In Sec 5.3's backward inverse-factorial sweep, derive $((i+1)!)^{-1} \cdot (i+1) \equiv (i!)^{-1} \pmod M$ purely by multiplying both sides by $i!$ (no ordinary fractions under $\pmod M$), include a concrete check ($M = 7, i = 2$: $6 \cdot 3 \equiv 4$, and $2! \cdot 4 = 8 \equiv 1 \pmod 7$), and gloss $M \nmid N!$ as "$M$ does not divide $N!$".

### Structural, Visual & Hygiene Majors
- **`[M1]` Canonical 9 Numbered Sections + 3 Back-Matter Sections:** Consolidate legacy Sec 2 + Sec 3 into **Section 2: Permutations, Combinations, and Advanced Counting**; renumber Sec 3 (Combinatorial DP), Sec 4 (Worked Examples), Sec 5 (C++23 Implementations), Sec 6 (Problem Pattern Recognition), Sec 7 (Summary & Complexity Reference), Sec 8 (Glossary), Sec 9 (Further Reading), plus the 3 unnumbered back-matter sections. Update all internal cross-references (`prereqbox`, `notationbox` titles, prose).
- **`[M2]` Preamble Parity, Print-Native Hygiene & Version History:** Bump `headheight=22pt`, sync minor deltas with `canonical_preamble.tex` (`\arraystretch=1.32`, `\whybeat`, `hyperref` order, `lstset`), delete duplicate `2026-11-29` Version History row, append one concise print-native `2026-12-11` row, wrap Further Reading URLs in `\url{https://...}`, change `"jump to"` (L354) to `"turn to"`, and add `(for integers a >= 0, b >= 1)` to `(a + b - 1) / b` (L351).
- **`[M3]` Embed All 5 Verified Figures (`stage3/diagrams.tex`) Verbatim:** Update all `\ref{fig:m01_*}` sites.
- **`[M4]` `\idxterm` Taxonomy & Complete Glossary:** Singularize existing plural `\idxterm` tags and expand to 15–18 Title Case singular entries (`Complementary Counting`, `Multiset Permutation`, `Circular Permutation`, `Derangement`, `Binomial Coefficient`, `Binomial Theorem`, `Bell Number`, `Catalan Number`, `Stirling Number!First Kind`, `Stirling Number!Second Kind`, `Lattice Path`, `Combinatorial Dynamic Programming`, `Lucas Theorem`, `Integer Partition`, etc.). Populate Glossary (*Core Concepts* and *Mathematical Symbols*) with all missing terms and symbols flagged by Persona 5.
- **`[M5]` Layout Breathing Room & Table Polish:** Separate stacked boxes on Stars & Bars pages with airy 2-paragraph narrative bridges; widen Sec 7 Complexity Table `Time` column to `p{2.6cm}` (col 1 `p{4.2cm}`) and use `prime~$M$`.

### Pedagogical Depth, Math Precision & Exercises Majors
- **`[M6]` Break Formulaic Cadence & De-Jargonize:** Give `overviewbox` a punchy curiosity hook; vary openings across Secs 1–2; fix `\examplebeat` placement in Sec 1.1; gloss `composite`, `\gcd`, `\equiv`, `\pmod M`, `\operatorname{lcm}`, big $\bigcup/\bigcap$ (in `notationbox`), replace `equivalence classes` with "non-empty clusters", and spell out `MLE`.
- **`[M7]` Clean-Slate Sec 1 (Foundations):** Hook Sec 1.1 with a dependent-choice puzzle (3-digit even numbers with distinct digits $\to$ most-constrained-slot-first) and fix Rule of Product wording (step $B$ has $n$ options *for every outcome* of step $A$); hook Sec 1.2 (Pigeonhole) with socks/handshakes + disguised subarray-sum-divisible-by-$n$ puzzle + $n \ge 0, m \ge 1$ & 1-sentence contradiction proof; show ugly direct casework in Sec 1.3 before flipping to complement.
- **`[M8]` Elevate Permutations Subsections (Sec 2):** Add **Adjacency Constraints** (super-block gluing + gap insertion) and fold Repetition into Sec 2.1 with $3^4$ vs. $4^3$ diagnostic; give Derangements a genuine $1/e$ curiosity pause, standardize coat-check wording, add $n \ge 2$ + **Partial Derangements** ($\binom{n}{k} D_{n-k}$); motivate Circular/Bracelets visually + state **distinct** items precondition + Burnside caveat; elevate Factoradic with base-10 vs. factorial place values, $n \ge 1$ & telescoping uniqueness ($\sum_{i=0}^{n-1} i\cdot i! = n! - 1$), `fig:m01_factoradic_blocks`, and **Permutation Ranking** (`3142` $\to k = 13$).
- **`[M9]` Clean-Slate Binomial Identities, Unified Lattice Paths & Binomial Theorem:** Elevate the 5 binomial identities into **Combinatorial Story Proofs** (telescoping trace + combinatorial proof & $n \ge r \ge 0$ for Hockey-Stick, plus iterative $\binom{n}{k} = \prod_{i=1}^r \frac{n-r+i}{i}$); unify Pascal/Grid Duality + redundant Sec 3.8 stub into one vivid Manhattan Lattice Paths subsection (bridge $(r,c) \to$ row $r+c$, col $r$ before `fig:m01_pascal_grid_duality`, and teach waypoint/avoidance counting); deepen Binomial Theorem ($n \ge 0$) with even-vs-odd subset parity payoff.
- **`[M10]` Deepen Stars & Bars, PIE, Catalan, Stirling & Bell:**
  - *Stars & Bars:* Add "pick $n$ scoops from $k$ flavors" / non-decreasing sequences; dedicated lower-bound trace ($n' < 0 \implies 0$); add **Slack-Variable Inequalities** ($\binom{n+k}{k}$), **Gap/Spacer Method** ($\binom{n-k+1}{k}$ and min gap $d$), and **Upper Bounds via Stars & Bars + PIE**.
  - *PIE:* Define $A_d$ up front; state finite sets ($n \ge 1$) and $m=0$ case; bridge $\binom{m}{1} - \binom{m}{2} + \dots$; **derive Derangements $D_n$ via PIE**; add non-coprime $\operatorname{lcm}$ watchout; walk through **Bitmask PIE** (masks `1..(1<<m)-1`, popcount parity, complexity).
  - *Catalan:* Curiosity hook; explicit 2-line coordinate cancellation in Reflection Principle ($P=(x,x+1) \to (n-1,n+1)$, noting $n \ge 1$ and $C_0=1$); concrete BST root-split cold-problem trace.
  - *Stirling & Bell:* Add $n \ge 1, k \ge 1$ preconditions; Bell numbers hook (rhyme schemes) + $B_{n+1} = \sum_{k=0}^n \binom{n}{k} B_k$; surjections labeled vs. unlabeled contrast + **PIE closed form** $k!\,S(n,k) = \sum_{j=0}^k (-1)^j \binom{k}{j}(k-j)^n$ ($O(k \log n)$ mod prime $p > k$).
- **`[M11]` Clean-Slate Sec 5 Code Prose Wrappers & Parity:** Embed `stage3/sec5_code.tex` verbatim; precede listings with concise whiteboard traces (`next_permutation` pivot-swap-reverse, `combine(4, 2)` pruning bound + Hockey-Stick complexity justification, `nCkExact` GCD cancellation, `countDivisiblePIE` overflow-safe LCM).
- **`[M14]` Fix Complexity Bounds, Triage Ladder & Twelvefold Way Matrix:** Update factorial precomputation to $O(N + \log p)$ (prime $p > N$); update $k$-th permutation speedup to `$O(k)$ amortized (up to $O(N!)$) $\to O(N^2)$`; label backtracking space `$O(k)$ aux (excluding output)`; clarify Bitmask PIE complexity; add `$N \ge 10^9$ / $10^{18}$` tier to Sec 6 Triage ladder; expand Sec 7 Quick Decision Matrix into a complete **$2 \times 2$ Items vs. Bins (Twelvefold Way)** table including **Integer Partitions** $p(n, k) = p(n-1, k-1) + p(n-k, k)$.
- **`[M15]` Upgrade Repetitive Exercises (Ex 4, Ex 5, Ex 6, Ex 12):**
  - Ex 4 (`Twist`): Replace duplicate Part 2 with inequality $x_1+x_2+x_3 \le 10$ or upper bound $x_1 \le 4$.
  - Ex 5 (`Trace`): Change divisors to non-coprime `4, 6, 9` in `[1, 100]` (testing $\operatorname{lcm}$).
  - Ex 6 (`Derive`): Replace repetitive $C_3$ with disguised Catalan (change-free `\$5`/`\$10` ticket booth for $n = 4$).
  - Ex 12 (`Trace`): Wrap $D_5$ in a Secret Santa story + add Part 2 (exactly $1$ fixed point: $\binom{5}{1} D_4 = 45$).

### Accepted Expansions
- **`[E1]` Lucas's Theorem for Small Prime Moduli ($p \le N$):** Concise formula box + tiny numeric example in Sec 5.3 / Sec 2 (explaining what to do when prime $p \le N$ breaks factorial inverses).
- **`[E2]` "Same Math, Different Disguise" Translation Clinic (Sec 6):** 3-problem warm-up before the keyword table stripping away disguises (non-decreasing arrays $\to$ Stars & Bars, rod cuts $\to$ lower-bounded Stars & Bars, non-adjacent racks $\to$ Gap Method).

### Pending `00.problem_solving_guide.tex` Sync Queue (Emit in `writer_handoff.md` for Phase E5.2)
- `"distribute identical items with max cap u per bin"` $\to$ Stars & Bars + PIE (`Mod. 01`)
- `"choose k non-adjacent elements from n"` $\to$ Gap / Spacer Method $\binom{n-k+1}{k}$ (`Mod. 01`)
- `"non-negative sum <= n"` $\to$ Slack-Variable Stars & Bars $\binom{n+k}{k}$ (`Mod. 01`)
- `"C(n, k) mod p with n <= 10^12, small k"` $\to$ $O(k)$ modular product / Lucas's Theorem (`Mod. 01`)
