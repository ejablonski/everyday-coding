# Stage 3A Diagram Report — Module 11 (`m11`)

- **Output Source:** `.agents/scratch/m11/stage3/diagrams.tex`
- **TikZ Libraries Used:** Strictly `arrows.meta,positioning,decorations.pathreplacing` (100% synced with `canonical_preamble.tex` and `complete_study_guide.tex`).
- **Compilation Verification:** Compiled standalone against the exact canonical preamble via `pdflatex -interaction=nonstopmode` (2 passes): **0 errors, 0 warnings, 0 overfull/underfull hboxes**.
- **Visual Inspection Verification:** Every figure rendered individually to PNG at 150 DPI via `pdftoppm -png -r 150` and inspected pixel-by-pixel. Two visual-polish iterations resolved right-card divider spacing in Fig. 4, title/axis/card spacing and origin tick overlap in Fig. 5, and header/bottom-margin clearance in Fig. 6. All temporary `.tex`, `.pdf`, `.aux`, `.log`, `.out`, and `.png` files were deleted from the external scratch directory.

---

## Visual Inspection Checklist (All 6 Figures)

| Label | Status | Width Range | Zero Collisions / Clipping | Canonical Colors Only | Zero `sloped` / Non-ASCII / Interactivity |
| :--- | :--- | :---: | :---: | :---: | :---: |
| `fig:m11_histogram_expansion` | **PASS** (Fixed `[M14]`) | `0.0..15.5 cm` | PASS — generous clearance below `if empty).` and above footer rule | PASS | PASS |
| `fig:m11_cascading_pops` | **PASS** (Fixed `[M14]`) | `0.0..15.4 cm` | PASS — balanced 3-column layout, clean `NGE[2] = 6` / `NGE[1] = 6` | PASS | PASS |
| `fig:m11_deque_sliding_window` | **PASS** (Fixed `[M14]`) | `0.0..15.3 cm` | PASS — balanced whitespace below `Two-Sided Maintenance Invariants:` | PASS | PASS |
| `fig:m11_trapping_water` | **PASS** (New `[E1]`) | `0.0..15.5 cm` | PASS — 4 distinct water layers, clean brace, roomy right-card rules | PASS | PASS |
| `fig:m11_prefix_deque` | **PASS** (New `[B5]`) | `0.0..15.5 cm` | PASS — clean origin ticks, readable chords/evictions, roomy right card | PASS | PASS |
| `fig:m11_cartesian_spine` | **PASS** (New `[E4]`) | `0.0..15.5 cm` | PASS — array aligned vertically to tree nodes, clear title & footer | PASS | PASS |

---

## Exact Data, Math & Placement Guidance for `prose-writer` (Prose-to-Diagram Parity)

1. **`fig:m11_histogram_expansion` (Section 2.4 — Largest Rectangle in Histogram)**
   - **Array:** $H = [2, 1, 5, 6, 2, 3]$ (indices `0..5`).
   - **Focus Bar:** $i = 2$ ($H[2] = 5$); left wall $\text{PSE}[2] = L = 1$ ($H[1] = 1$), right wall $\text{NSE}[2] = \text{NLE}[2] = R = 4$ ($H[4] = 2$).
   - **Calculation:** $\text{Width} = 4 - 1 - 1 = 2$ (bars $\{2, 3\}$), $\text{Area} = 5 \times 2 = 10$.
   - **Placement:** Immediately after the Mini-Example walkthrough for $H = [2, 1, 5, 6, 2, 3]$ in Section 2.4. Reference via `Figure~\ref{fig:m11_histogram_expansion}`.

2. **`fig:m11_cascading_pops` (Section 3 — Amortized Analysis / Cascading Pops)**
   - **Array:** $A = [7, 4, 2, 6]$ (indices `0..3`), zooming in on incoming $A[3] = 6$.
   - **Stack Transition:** Before: `[0(7), 1(4), 2(2)]` (top = `2`). Incoming `6` pops `2` ($\text{NGE}[2] = 6$) and `1` ($\text{NGE}[1] = 6$), stops at `0` ($7 > 6$), pushes `3`. After: `[0(7), 3(6)]`.
   - **Notation Note:** Uses strict index notation `NGE[2] = 6` and `NGE[1] = 6` (with caption clarifying index `3` when returning indices vs. value `6`).
   - **Placement:** Inside Section 3's amortized/visual walkthrough subsection. Reference via `Figure~\ref{fig:m11_cascading_pops}`.

3. **`fig:m11_deque_sliding_window` (Section 2.5 or Section 3 — Monotonic Deque Sliding Window)**
   - **Array:** $A = [1, 3, -1, -3, 5, 3, 6]$, $K = 3$, zooming in on window $W_4 = [2 \dots 4] = [-1, -3, 5]$ when $A[4] = 5$ arrives.
   - **Deque Transition:** Prior deque `[1(3), 2(-1), 3(-3)]`. Front expiry removes `idx 1` ($1 \le 4 - 3$). Rear pruning pops `idx 3` ($-3 \le 5$) and `idx 2` ($-1 \le 5$). Pushes `idx 4`. Active window max: $A[\texttt{dq.front()}] = A[4] = 5$.
   - **Placement:** Integrated inside Section 2.5 or Section 3 alongside full walkthrough prose (avoid stranding on a float-only page). Reference via `Figure~\ref{fig:m11_deque_sliding_window}`.

4. **`fig:m11_trapping_water` (Section 3 — Horizontal Basin Layering / Trapping Rain Water `[E1]`)**
   - **Array:** $H = [4, 2, 0, 3, 2, 5]$ (indices `0..5`).
   - **Water Layers (in pop order):**
     - `L1` ($R=3, \text{mid}=2, L=1$): $(\min(2,3)-0) \times (3-1-1) = 2 \times 1 = 2$.
     - `L2` ($R=3, \text{mid}=1, L=0$): $(\min(4,3)-2) \times (3-0-1) = 1 \times 2 = 2$.
     - `L3` ($R=5, \text{mid}=4, L=3$): $(\min(3,5)-2) \times (5-3-1) = 1 \times 1 = 1$.
     - `L4` (**highlighted active layer**, $R=5, \text{mid}=3, L=0$): $(\min(4,5)-3) \times (5-0-1) = 1 \times 4 = 4$.
     - **Total Water:** $2 + 2 + 1 + 4 = 9$.
   - **Right Card Contrast:** Explicitly pairs Histogram (Increasing Stack, popped ceiling) vs. Trapping Rain Water (Decreasing Stack, popped floor).
   - **Placement:** Inside the Trapping Rain Water subsection in Section 3 (or Section 4 worked trace). Reference via `Figure~\ref{fig:m11_trapping_water}`.

5. **`fig:m11_prefix_deque` (Section 3 — Prefix Sums + Increasing Monotonic Deque `[B5]`)**
   - **Array & Target:** $A = [2, -1, 3, -2, 4]$, $S = 4$.
   - **Prefix Sums:** $P = [0, 2, 1, 4, 2, 6]$ (indices `0..5`).
   - **Back Evictions (red dashed):** $r=2$ evicts `1` ($P[1]=2 \ge P[2]=1$); $r=4$ evicts `3` ($P[3]=4 \ge P[4]=2$).
   - **Front-Pop Valid Chords (green):** $0 \to 3$ ($4 - 0 = 4 \ge 4$, len $3$); $2 \to 5$ ($6 - 1 = 5 \ge 4$, len $3$); $4 \to 5$ ($6 - 2 = 4 \ge 4$, **len $1$**, subarray $A[4 \dots 4] = [4]$).
   - **Placement:** Inside the Prefix Sums + Monotonic Deque subsection (`[B5]`, cross-linked to `\modlink{m13}{Module~13}`). Reference via `Figure~\ref{fig:m11_prefix_deque}`.

6. **`fig:m11_cartesian_spine` (Section 3 — Linear-Time Min-Cartesian Tree `[E4]`)**
   - **Array:** $A = [3, 1, 5, 2, 4]$ (indices `0..4`).
   - **Tree Structure:** Root `1` (`val 1`); `left[1] = 0` (`val 3`), `right[1] = 3` (`val 2`); `left[3] = 2` (`val 5`), `right[3] = 4` (`val 4`).
   - **Right Spine = Final Increasing Stack (base to top):** `[1(val 1), 3(val 2), 4(val 4)]`.
   - **Highlighted Subtree Span:** Node `3` has subtree $\{2, 3, 4\} = (\text{PSE}[3], \text{NSE}[3]) = (1, 5)$.
   - **Placement:** Inside the Structural Unification / Min-Cartesian Tree subsection (`[E4]`, cross-linked to `\modlink{m15}{Module~15}` and `\modlink{m16}{Module~16}`). Reference via `Figure~\ref{fig:m11_cartesian_spine}`.
