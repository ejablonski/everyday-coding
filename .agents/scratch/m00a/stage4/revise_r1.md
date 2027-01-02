# Stage 4 Round-1 Consolidated Revise List (`m00a` — `00.problem_solving_guide.tex`)

- **Round 1 Verdicts:** `post-tech-visual`: **PASS** | `post-human`: **REVISE** (3 items) | `post-scholar`: **REVISE** (2 items; 1 overlaps `post-human` on L982).
- **Specialist Re-Run Needed:** None (`cpp-engineer` skipped for `00A`; all 4 TikZ diagrams verified `PASS` by `post-tech-visual` — do NOT alter any TikZ figure!). Run fresh **`revision-writer` (Template S3-R)** ONLY.
- **Strict Rule:** Fix all 4 items below thoroughly; do NOT introduce unrelated new-topic scope creep, do NOT alter any TikZ figure, keep zero interactivity wording, keep all 22 historical Version History rows verbatim (update only the existing `2027-01-02` row if needed rather than adding a duplicate date row).

---

## Consolidated Action Items (`R1-1` through `R1-4`)

### `[R1-1]` `[BLOCKER]` Clean-Slate Rewrite Section 6 Glossary (`post-human` `[M15]` / `THIN-OR-DRY`)
- **Location:** `learning_materials/00.problem_solving_guide.tex` Lines 1276–1323 (Section 6: Glossary of Terms and Symbols).
- **Issue:** Section 6 still packs 3–5 unrelated concepts into mega-bullets (`CRT & SPF`, `PIE, LIS, LCS, & TSP`, `Euler Tour, Tree Diameter, Binary Lifting LCA, Rerooting DP, & BST`, `PIP, Convex Hull, AABB, SAT, & SAP`) and 6–8 symbols per bullet line, making cold lookup painful. It also omits 12+ acronyms/terms used elsewhere in `00A`: **`RMQ`, `SOS DP`, `LCP`, `MRV`, `CSP`, `EDF`, `FOV`, `LSB`, `RAII`, `popcount`**, plus explicit expansions of **`BFS`, `DFS`, `BS`, and `DP`**.
- **Fix:** `[CLEAN-SLATE REWRITE]` Section 6 into crisp, scannable **one-concept-per-entry** items under *Core Concepts* (either alphabetical or cleanly grouped with one short bold headword per bullet, warm plain-English definition, and `\modlink` home-module pointer) plus a crisp, scannable *Mathematical Symbols* list/table (1–3 tightly related symbols per row/bullet, never 6–8 unrelated symbols jammed together!) covering **100% of acronyms and symbols** used anywhere in `00A` (preserving `(S, \star, e)`, `$0! = 1$`, `"Stirling numbers of the second kind"`, `"$O(1)$ amortized per element ($O(N)$ total)"`, `K_X`, `B_w, B_h`, `d(N)`, `P(n,k)`, `R_{\max}`, `[L,R]` vs. `[L,R)`, etc.).

### `[R1-2]` `[MAJOR]` Fix 6 Signal Index Plain-English Cells + Power Tower Math (`post-human` `[M11]` + `post-scholar` `NEW-REGRESSION`)
- **Location:** `learning_materials/00.problem_solving_guide.tex` Lines 982–983, 994–995, 1020, 1025, 1064 (Section 3: Signal Index).
- **Issue & Exact Fixes:**
  1. **L982 (Power Tower `a^{b^c} mod n`):** Undefined `$x$` and `$m$` collide with `$\bmod m$` in the same row, and reducing a power-tower exponent mod $m$ (or $n$) instead of $\phi(n)$ is mathematically false (e.g., $2^{10} \equiv 4 \pmod 5 \neq 2^{5+(10\bmod 5)} \equiv 2 \pmod 5$). **Fix:** Replace `$x < m \text{ ? } x : m + (x \bmod m)$` with `saturate exponent $x = b^c$ via $x < \phi(n) \text{ ? } x : \phi(n) + (x \bmod \phi(n))$` (matching `02.modular_arithmetic.tex` L1150–1159).
  2. **L983 (`p-adic ratios`):** Replace unexplained `"p-adic ratios"` with plain English: track `(non-p product, count of p factors)` separately so zero-mod-$p$ factors cancel cleanly before reducing modulo $p$.
  3. **L994 (`Reduce vectors over \mathbb{F}_2`):** Replace linear-algebra jargon with plain English: maintain at most $B$ independent bit-masks (one per leading bit) that generate every achievable subset XOR.
  4. **L995 (`SOS DP` defining itself):** Replace self-referential `"SOS DP"` meaning with plain English: sum or aggregate values across every submask of every mask by sweeping one bit dimension at a time.
  5. **L1020 (misplaced `use safe_mod`):** Remove `(use safe_mod)` from the *exact sum $K$* row (exact sum uses no modulo—`safe_mod` belongs only to Mod-$K$ divisibility in Section 3.2).
  6. **L1025 (`MRV`) & L1064 (`seam-closure node`):** Gloss `MRV` inline as *"pick the cell with fewest legal choices first"* and `seam-closure` inline as *"store best prefix, best suffix, total, and internal answer so adjacent halves merge cleanly"*.

### `[R1-3]` `[MAJOR]` Fix 64-Bit Miller--Rabin Complexity & Sieve Grouping (`post-scholar` `NEW-REGRESSION` `[M12]`)
- **Location:** `learning_materials/00.problem_solving_guide.tex` Line 1219 (Section 5 Complexity Reference) and Line 746 (Section 1.3 Size Sieve callout).
- **Issue:** L1219 lists 64-bit Miller--Rabin as `$O(12 \log^2 N)$`, contradicting the table's word-RAM `$O(1)$`-multiply model (L1214), contradicting `03.number_theory.tex` L2094 (`$O(k \log N)$ ($k = 12$)`), and embedding a literal constant `12` inside $O(\cdot)$; meanwhile L746 loosely groups `"64-bit Miller--Rabin"` under `$O(\sqrt{N})$`.
- **Fix:** Change L1219 Time cell to `$O(k \log N)$ ($k = 12$)` (matching `03.number_theory.tex`), and at L746 move `"64-bit Miller--Rabin"` out of the `$O(\sqrt{N})$` clause into the `$O(\log N)$` group alongside Binary Search / Fast Exp (keeping `$O(\sqrt{N})$` strictly for trial division / Segmented Sieve).

### `[R1-4]` `[MAJOR]` Unambiguously Trigger Goal A on Exercise 4 P11 (`post-human` `[B11]` / `NEW-REGRESSION`)
- **Location:** `learning_materials/00.problem_solving_guide.tex` Line 1391 (Exercise 4, P11) and Line 1445 (`sol:ex4` P11).
- **Issue:** P11 asks to compute the hop sum for *every* intersection $u$ (never mentioning min or max), yet `sol:ex4` routes it straight into Goal A ("Find Min / Max") $\to$ A5 (`Trees / All-Roots`), creating a mismatch if a cold reader enters Goal D (static tree queries).
- **Fix:** Tighten P11's prompt to ask *"find the hub intersection minimizing total road hops to all other intersections (and report the total hop sum for every $u$)"* so Goal A $\to$ A5 (`Trees / All-Roots`) is unambiguously triggered while preserving Rerooting Tree DP as the exact winning tool, and update `sol:ex4` P11's one-line explanation to match cleanly.
