# Stage 3A Diagram Report — `m02` (`learning_materials/02.modular_arithmetic.tex`)

## Delivered Figures

All verified drop-in `\begin{figure}...\end{figure}` environments live in `.agents/scratch/m02/stage3/diagrams.tex`. Both figures use only canonical `canonical_preamble.tex` / `complete_study_guide.tex` TikZ libraries (`arrows.meta,positioning,decorations.pathreplacing`) and canonical palette colors (`primaryblue`, `accentteal`, `accentamber`, `codegreen`, `codebg`, `codeframe`, `codeink`, `codegray`), with native `0..15.6cm` outer container widths (zero `\resizebox` or `scale=` double-scaling) and zero reader-facing interactivity wording.

| Worklist ID | Label | Placement Guidance for `prose-writer` |
| --- | --- | --- |
| `[E1]` | `\label{fig:m02_cycle_lollipop}` | **Section 3.3 (Finite-State Cycle Period Skipping)** right after introducing the handle ($\mu$), cycle ($\lambda$), and skip formula $\mu + ((K - \mu) \bmod \lambda)$. Also cross-reference from **Section 2.8** when explaining why non-coprime powers enter a lollipop tail under Generalized Euler's Theorem. |
| `[E2]` | `\label{fig:m02_montgomery_peel}` | **Section 2.5 ($O(N)$ Batch Modular Inverses & Montgomery's Trick)** immediately after motivating Montgomery's Trick ("one crate vs. $N$ individual shipments") and walking through `[2, 3, 5, 2] mod 7`. |

*(Existing verified figures `fig:m02_mod_clock`, `fig:m02_bin_exp`, `fig:m02_crt_clocks`, and `fig:m02_residue_buckets` remain untouched with zero label collisions.)*

---

## Independent Python Arithmetic Verification

1. **`fig:m02_cycle_lollipop` (`f(x) = (x^2 + 3) mod 11`, `x_0 = 0`):**
   - Sequence: `x_0 = 0`, `x_1 = 3`, `x_2 = 1`, `x_3 = 4`, `x_4 = 8`, `x_5 = 1` (repeat!).
   - Handle length $\mu = 2$ (`0 -> 3 -> 1`), cycle entry node `1` (`x_2`), cycle length $\lambda = 3$ (`1 -> 4 -> 8 -> 1`).
   - Worked jump ($K = 100$): $K - \mu = 98$, $98 \bmod 3 = 2$ ($32$ full laps), $\text{idx} = 2 + 2 = 4 \implies x_{100} = x_4 = 8$ (verified directly by iterating $100$ steps in Python).
2. **`fig:m02_montgomery_peel` (`a = [2, 3, 5, 2] mod 7`):**
   - Forward prefix products $P_i = \prod_{j=0}^{i} a_j \bmod 7$: `P = [2, 6, 2, 4]`.
   - Single expensive modular inverse: $P_3^{-1} = 4^{-1} \equiv 2 \pmod 7$ ($4 \cdot 2 = 8 \equiv 1 \pmod 7$).
   - Backward peel-off ($\text{inv} = P_i^{-1} \bmod 7$):
     - $i = 3$: $\text{inv} = 2$, $a_3^{-1} = (2 \cdot P_2) \bmod 7 = (2 \cdot 2) \bmod 7 = 4$; peel $a_3 = 2 \implies \text{inv} = (2 \cdot 2) \bmod 7 = 4$.
     - $i = 2$: $\text{inv} = 4$, $a_2^{-1} = (4 \cdot P_1) \bmod 7 = (4 \cdot 6) \bmod 7 = 3$; peel $a_2 = 5 \implies \text{inv} = (4 \cdot 5) \bmod 7 = 6$.
     - $i = 1$: $\text{inv} = 6$, $a_1^{-1} = (6 \cdot P_0) \bmod 7 = (6 \cdot 2) \bmod 7 = 5$; peel $a_1 = 3 \implies \text{inv} = (6 \cdot 3) \bmod 7 = 4$.
     - $i = 0$: $\text{inv} = 4$, $a_0^{-1} = (4 \cdot 1) \bmod 7 = 4$.
   - Recovered inverses: `[4, 5, 3, 4]`; verified $(a_i \cdot a_i^{-1}) \bmod 7 = 1$ for all $i \in \{0, 1, 2, 3\}$.
   - Exact multiplication count: $(N - 1)$ forward $+ 2(N - 1)$ backward $= 3(N - 1)$ multiplications (for $N = 4$: $3 + 6 = 9$ multiplications) plus $1$ modular inverse.

---

## Visual Inspection Checklist (Rendered via `pdflatex` + `pdftoppm -png -r 150`)

- **Pass 1 defects caught & fixed:**
  - `fig:m02_montgomery_peel`: Routed the two amber arrows directly into the west border of the `2. One Inverse!` card (`(p3.east) -- (oneinv.west |- p3.east)` and `(oneinv.west |- v3.east) -- (v3.east)`) instead of `-|` / `|-` to `north`/`south` so arrows never cross the card border or text; increased bottom padding under Row 4 formulas; tightened exact multiplication count from `3N - 2` to `3(N - 1)`.
  - `fig:m02_cycle_lollipop`: Switched the bottom Pigeonhole Guarantee strip from a multi-line `text width` paragraph (which caused stretched math glue) to a single-line `minimum width=14.9cm` banner flush with the `0.35..15.25` inner panels.
- **Final PNG inspection (both figures):**
  - Zero text/arrow collisions or overlapping labels.
  - Zero clipped margins or overflowing nodes (`0..15.6cm` outer cards sit cleanly inside A4 `0.85in` margins).
  - Crisp arrow routing, clear readable subscripts, restrained canonical color harmony (zero red used for neutral states).
  - All temporary `.tex`, `.pdf`, `.aux`, `.log`, `.out`, and `.png` files deleted from external scratch directory.
