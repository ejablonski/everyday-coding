# Stage 3A Diagram Artist Report — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

- **Deliverable:** `.agents/scratch/m12/stage3/diagrams.tex` (`6` verified `figure` environments: `3` upgraded + `3` new)
- **Preamble & Compendium Compatibility:** Verified verbatim against `.agents/skills/learning-materials/references/canonical_preamble.tex` using ONLY active TikZ libraries `arrows.meta,positioning,decorations.pathreplacing`, canonical palette colors (`primaryblue`, `accentteal`, `accentamber`, `codegreen`, `codeblue`, `codegray`, `codeframe`, `codebg`, `codeink`, `white`), and zero red accents.
- **Standalone Build Status:** `pdflatex -interaction=nonstopmode` (2 passes) — **0 errors, 0 warnings, 0 overfull `\hbox`, 0 underfull `\hbox`**.
- **Mathematical Verification:** All 6 figures' arithmetic and bit transitions independently asserted via Python (`ALL 6 FIGURE MATH ASSERTIONS PASSED`).
- **Temp Cleanup:** `/tmp/m12_diag/` deleted after final 150-DPI PNG inspection; zero PNGs or LaTeX build artifacts saved in `.agents/scratch/` or `learning_materials/`.

---

## Figure Inventory & Placement Guidance for `prose-writer`

*(Note: Existing `fig:m12_bit_anatomy` and `fig:m12_twos_complement_lsb` are preserved verbatim by `prose-writer` with `m12_` label prefixes, giving `8` total figures in Module 12.)*

| # | Label | Status | Target Section & Placement | Native Frame | Visual Inspection (150 DPI PNG) |
| :-: | :--- | :--- | :--- | :---: | :--- |
| 1 | `fig:m12_kernighan_strip` | Upgraded (Fig. 3) | **Sec. 2.3** (after Clear Lowest Set Bit / Power-of-Two `formulabox`) | `15.3cm x 8.70cm` | **PASS** — `bFlip` recolored to `accentamber` (zero red); `$0^m$`/`$1^m$`/`$\land$` replaced with `\underbrace{0\dots 0}_{m}`, `\underbrace{1\dots 1}_{m}`, and plain-English `and`; Step 2 bit headers added and vertical rhythm tightened to eliminate the left-panel void; C++23 bullet fits cleanly on one line with zero overflow. |
| 2 | `fig:m12_prefix_xor` | Upgraded (Fig. 4) | **Sec. 2.5** (after `O(1)` Range XOR Query `formulabox` and concrete `$P = [0, 4, 3, 1, 8, 13, 12]$` trace) | `15.3cm x 8.00cm` | **PASS** — Green `Target Subarray [2, 4]` frame bottom lowered from `1.38` to `1.22` (symmetric top/bottom padding around `idx 2/3/4 (target)`); `Prefix P[5]` shifted down `0.15cm` to `0.40` with concrete totals `= 13`, `= 3`, and `(3 \oplus 13 = 14)` clearly displayed. |
| 3 | `fig:m12_column_ledger` | **NEW** | **Sec. 2.6** (Column Ledger Pattern & Bit-Migration Sum-of-Squares) | `15.3cm x 8.00cm` | **PASS** — Stacks `$A = [2, 6, 5, 8]$` into `b3..b0`, highlights `count[k] = [1, 2, 2, 1]` in `accentteal`, routes clean transition arrow into greedy repacking `$v_1 = 15$`, `$v_2 = 6$` (`$v_3, v_4 = 0$`), and highlights `$15^2 + 6^2 = 225 + 36 = 261$` with crisp 2-line footer and generous panel margins. |
| 4 | `fig:m12_submask_lattice` | Upgraded (Fig. 5) | **Sec. 3.2** (after `$O(3^N)$` All-Submasks `formulabox`) | `15.3cm x 8.75cm` | **PASS** — `#6` offset below-left of `2 (0010)` completely clear of diagonal edge `10 -> 2`; subtle dashed `accentteal` jump arrow connects `8 (1000)` to `3 (0011)` straight through the open center diamond with a white-backed `skip 7, 6, 5, 4` pill and zero Hasse-edge collisions. |
| 5 | `fig:m12_gospers_hack` | **NEW** | **Sec. 3.3** (Gosper's Hack, right after the 5-step trace on `$N = 6, K = 3, \text{set} = 22$`) | `15.3cm x 10.00cm` | **PASS** — Harmonized bit-lane visual style with `fig:m12_twos_complement_lsb`; 6 lanes (`b5..b0`) trace `set = 22 (010110_2) -> c = 000010_2 -> r = 011000_2 (24) -> diff = 001110_2 (14) -> tail = 000001_2 (1) -> next = 011001_2 (25)` with clean `+c` carry-ripple arrow and amber trim-and-slide shift arrow. |
| 6 | `fig:m12_tsp_bitmask_dp` | **NEW** | **Sec. 3.4** (Bitmask DP Patterns, paired with the 4-city TSP overlapping-subproblem trace) | `15.3cm x 7.47cm` | **PASS** — Compact 5-column DAG showing `$0 \to 1 \to 2 \to 3$` (cost `17`, dashed amber discarded) and `$0 \to 2 \to 1 \to 3$` (cost `10`, solid green kept) merging into shared state `dp[1111][3] = 10` before closing via `+4` back to city `0` for optimal tour `14`. |

---

## Synchronization Notes for `prose-writer`

1. **4-City TSP Edge Costs (`fig:m12_tsp_bitmask_dp`):** The diagram uses the clean symmetric 4-city cost matrix:
   - `c(0,1) = 4`, `c(0,2) = 2`, `c(0,3) = 4`, `c(1,2) = 5`, `c(1,3) = 3`, `c(2,3) = 8`.
   - Path A (`0 -> 1 -> 2 -> 3`): `0 -> 4 -> 9 -> 17` (discarded at `dp[1111_2][3]`).
   - Path B (`0 -> 2 -> 1 -> 3`): `0 -> 2 -> 7 -> 10` (wins `min(17, 10) = 10`).
   - Closing back to city `0` (`+ c(3,0) = 4`) gives `14`, which is also the globally optimal 4-city tour (`0 -> 2 -> 1 -> 3 -> 0` and its reverse `0 -> 3 -> 1 -> 2 -> 0` both tie at `14`). Align the Sec. 3.4 / Worked Example 4-city trace with these exact weights for 100% prose-to-diagram fidelity!
2. **Prefix XOR Array (`fig:m12_prefix_xor`):** Uses `$A = [4, 7, 2, 9, 5, 1]$` with `$P = [0, 4, 3, 1, 8, 13, 12]$`, `$P[2] = 3$`, `$P[5] = 13$`, `$P[2] \oplus P[5] = 14$`, matching `[M8]` verbatim.
3. **Column Ledger (`fig:m12_column_ledger`):** Uses `$A = [2, 6, 5, 8]$` (`count[3..0] = [1, 2, 2, 1]`, `$v_1 = 15$`, `$v_2 = 6$`, `$15^2 + 6^2 = 261$`), matching `[M13]` verbatim.
4. **Gosper's Hack (`fig:m12_gospers_hack`):** Uses `$N = 6, K = 3, \text{set} = 22 = 010110_2$` (`c = 2`, `r = 24`, `diff = 14`, `t = 1`, `tail = 1`, `next = 25 = 011001_2`).
5. **Every `\label{fig:m12_...}`** must be referenced via `\ref{fig:m12_...}` in adjacent prose.
