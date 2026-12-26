# Stage-3A Diagram Report — `m14` (`14.heaps_and_priority_queues.tex`)

- **Deliverable:** `.agents/scratch/m14/stage3/diagrams.tex`
- **TikZ Libraries Used:** `arrows.meta,positioning,decorations.pathreplacing` (100% synced with `.agents/skills/learning-materials/references/canonical_preamble.tex`; zero custom macros or un-synced packages).
- **Compilation Check:** Standalone `pdflatex -interaction=nonstopmode` (2 passes, canonical A4 `0.85in`-margin preamble) — **0 errors, 0 warnings, 0 overfull/underfull `\hbox`**.
- **Visual Inspection:** Every figure rendered to 150-DPI PNG via `pdftoppm -png -r 150` in `/tmp/m14_diag`, inspected at high resolution, refined across 2 polish passes (Figures 3 and 5), re-verified, and `/tmp/m14_diag` deleted completely.
- **Note on Existing Figure 3 (`fig:two_heap_median`):** Retained verbatim by `prose-writer` (previously verified with 0 collisions); rename its label to `\label{fig:m14_two_heap_median}` and reference it inline in Section 3.3 for **6 total figures** in the finished chapter.

---

## Figure Inventory & 150-DPI Visual Inspection Checklist

| # | Label | Status | Target Placement (`prose-writer`) | Bounding Box (`cm`) | 150-DPI Visual Inspection Result |
|---|---|---|---|---|---|
| 1 | `fig:m14_heap_array_layout` | Upgraded Fig. 1 | **Section 1.2** (*Pointer-Free Flat Array Layout*), right after the 0-based parent/child index derivation | `~12.8 x 8.9` | **PASS** — `i=0` moved cleanly to `left=2pt of n0` (matching `i=1, i=3, i=7`) and title banner raised to `y = 6.18`; zero crowding, crisp arcs `$2(1)+1=3$` & `$2(1)+2=4$`, clean internal/leaf braces. |
| 2 | `fig:m14_sift_up_down` | Upgraded Fig. 2 | **Section 2.1** (*Push `sift_up` and Pop `sift_down`*), right after the "Always Swap with the Best Child" Watch-Out | `15.50 x 5.50` | **PASS** — Panel A tree shifted right (`L0` at `x = 4.30`, `L7` at `x = 1.55`) with tightened `bend left=18` arrows; `swap 1`, `swap 2`, and `stop: $4 \ge 3$` sit comfortably inside Panel A (`x = 0.0`) with generous padding. Panel B spotless (`swap 1`, `swap 2`, `popped!`). |
| 3 | `fig:m14_k_way_merge` | **NEW** | **Section 3.2** (*$K$-Way Merge & Disguised 2D Frontiers*), right after introducing the $K$-list active-head frontier | `15.50 x 5.45` | **PASS** — 3-panel page-wide layout: $L_0 = [1, 7, 10]$ (with `1` faded as `popped` and `7` highlighted), $L_1 = [2, 5, 11]$ (`2` highlighted green as `min head`, `5` marked `next`), $L_2 = [3, 6, 8]$ (`3` highlighted); 3 non-crossing arrows feeding the 3-node Frontier Min-Heap (`(2, L1, idx 0)` root, `(3, L2, idx 0)` & `(7, L0, idx 1)` children); Merged Output `[1, 2, ...]` + `Next Transition` box + full-width `Frontier Invariant` strip. Balanced margins, 0 crossings. |
| 4 | `fig:m14_lazy_deletion` | Upgraded Fig. 4 | **Section 3.4** (*Lazy Deletion, Periodic Compaction, ID-Stamped Updates & Indexed Heaps*), after introducing single-heap lazy deletion and `prune()` | `15.50 x 5.05` | **PASS** — Raw ASCII `1 -> 0 (pop)` replaced with clean math `$1 \to 0$ (pop)` in the `delayed` Count Ledger; `prune() fires!` and `buried tombstone` callouts, dashed red tombstones (`2`, `5`), and `Three Non-Negotiable Rules` box all have generous whitespace and zero collisions. |
| 5 | `fig:m14_two_queue_sim` | **NEW** | **Section 3.5** (*Event-Driven Simulation, Two-Queue Cooldown/Unlock & Regret Greedy*), framing the unified two-queue simulation loop | `15.50 x 8.45` | **PASS** — Stacked full-width 2-panel architecture: Panel A (Cooldown Scheduler: `Ready Max-Heap` $\to$ `CPU Execution Slot` (`tick = t`) $\to$ `Cooldown FIFO Queue` `(ready=t+d+1, rem-1)` with `if rem > 1` guard and clean orthogonal re-entry loop back to Ready Max-Heap when `tick >= front.ready`); Panel B (Threshold-Unlock & Regret Pool: `Locked Items (Sorted / Heap)` $\to$ `Unlock Gate` (`resource >= threshold`) $\to$ `Active Max-Heap (Banked Pool)` + full-width `Unified Loop` insight strip). All 3 cards in each row have identical height (`1.42cm`) and zero line-wrap unevenness. |

---

## Placement & Cross-Reference Guidance for `prose-writer`

1. **Verbatim Embedding:** Copy all 5 `\begin{figure}[htbp]...\end{figure}` environments verbatim from `.agents/scratch/m14/stage3/diagrams.tex` into their target sections listed above.
2. **Inline Cross-References (Required by `[M16]`):** Refer to every figure explicitly in surrounding prose using `\ref{fig:m14_...}`:
   - Section 1.2: `Figure~\ref{fig:m14_heap_array_layout}`
   - Section 2.1: `Figure~\ref{fig:m14_sift_up_down}`
   - Section 3.2: `Figure~\ref{fig:m14_k_way_merge}`
   - Section 3.3: `Figure~\ref{fig:m14_two_heap_median}` (retained existing diagram with renamed label)
   - Section 3.4: `Figure~\ref{fig:m14_lazy_deletion}`
   - Section 3.5: `Figure~\ref{fig:m14_two_queue_sim}`
3. **Palette & Print-Native Verification:**
   - Every caption is 100% print-native (zero interactivity wording).
   - Red (`red!70!black` dashed) is used strictly for deleted/popped/tombstone states (`fig:m14_sift_up_down` Panel B popped root `3`; `fig:m14_lazy_deletion` dead tombstones `2` and `5`).
   - All diagrams fit natively within A4 `0.85in`-margin `\textwidth` (`<= 15.50cm`) with zero `\resizebox` or `scale=` double-scaling.
