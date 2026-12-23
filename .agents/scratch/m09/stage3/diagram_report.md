# Stage 3A Diagram Artist Report (`m09`: `learning_materials/09.string_algorithms.tex`)

- **Output Source:** `.agents/scratch/m09/stage3/diagrams.tex`
- **Active TikZ Libraries Used:** `arrows.meta, positioning, decorations.pathreplacing` (100% synced with `canonical_preamble.tex` and `complete_study_guide.tex`; zero extra packages or custom preamble macros).
- **Build & Visual Verification:** All 5 figures compiled cleanly with `pdflatex -interaction=nonstopmode` (0 errors, 0 Overfull `\hbox` warnings), rendered to 150 DPI PNGs via `pdftoppm`, visually inspected across 3 iterations, and temporary build/PNG scratch files were deleted completely afterward.

---

## Delivered Figures & Placement Guidance for `prose-writer`

| # | Figure Label | Target Section | Status | Placement & Cross-Reference Guidance |
|---|---|---|---|---|
| 1 | `fig:m09_rabin_karp_rolling` | Section 2.1 (Polynomial Rolling Hash / Rabin-Karp) | Fixed & Renamed | Place immediately after the rolling-hash update / prefix-hash `formulabox`. Reference in prose as `Figure~\ref{fig:m09_rabin_karp_rolling}` and update the old `watchoutbox` reference from `fig:rabin_karp_rolling` to `fig:m09_rabin_karp_rolling`. |
| 2 | `fig:m09_kmp_fallback` | Section 2.2 (KMP & Prefix Function) | Renamed & Verified | Place right after the prefix-function `formulabox` and fallback trace on `T = "ABABABC"` / `P = "ABABC"`. Cite explicitly in body prose as `Figure~\ref{fig:m09_kmp_fallback}` (fixes prior unreferenced figure `[M3]`). |
| 3 | `fig:m09_zbox_mirror` | Section 2.3 (The Z-Algorithm) | **NEW** | Place right after teaching the "photocopied ribbon" mental model and the 3 Z-box cases (mirror reuse on `"aabxaab"` vs. right-wall clamping on `"aaab"`). Reference in prose as `Figure~\ref{fig:m09_zbox_mirror}`. |
| 4 | `fig:m09_trie_vector_pool` | Section 2.4 (Tries / Prefix Trees) | Fixed & Renamed | Place right after explaining flat vector-pool indexing and `pass_count` / `end_count` node augmentation. Reference in prose as `Figure~\ref{fig:m09_trie_vector_pool}` (matches Listing 5.4's `Trie::Node`). |
| 5 | `fig:m09_manacher_mirror` | Section 2.7 (Manacher's Algorithm) | **NEW** | Place right after deriving the hall-of-mirrors symmetry rule `i' = 2C - i`, clamping `min(R - i, P[i'])`, and index decoding (`start = (i - P[i]) / 2`, `length = P[i]`) on `"ababab"`. Reference in prose as `Figure~\ref{fig:m09_manacher_mirror}` (aligns directly with Section 4 Worked Example 6). |

---

## Visual Inspection Checklist & Iteration Log

All 5 rendered 150 DPI PNGs passed every visual & `SKILL.md` criterion:
- **Zero spatial collisions or clipped borders** (verified on final PNGs).
- **Native page-wide geometry (`0..15.6cm`)** with zero double-scaling (`\resizebox` / `scale=` avoided completely).
- **Restrained canonical palette** (`primaryblue`, `accentteal`, `codegreen`, `accentamber`, `codegray`, `codebg`/`codeframe`), with muted red (`red!70!black` / `lmprunedarrow`) strictly reserved for mismatches, clamped overflow, and unverified right-wall boundaries.
- **Strict ASCII-only LaTeX source** (`--`, `---`, `` `` ``, `''`) and **zero interactivity wording** in all captions and annotations.

### Per-Figure Fixes & Iteration Audit

1. **`fig:m09_rabin_karp_rolling`** (2 iterations):
   - Shifted tape rightward (`C0` at `x = 3.25cm`, `W_1` left border at `x = 2.38cm`) to eliminate the legacy `Text T:` collision.
   - Anchored the amber eviction arrow (`- val('a') * B^2`) cleanly on `W_1`'s outer bottom border (`y = 3.04`) and the green ingestion arrow (`+ val('d')`) cleanly on `W_2`'s outer bottom border (`y = 2.74`) so no arrow slices any dashed frame.
   - Updated the bottom Double Hashing card to byte-safe prime bases `(311, 10^9+7)` and `(317, 10^9+9)` (`B > 256`, plus runtime-randomized `B in [257, M - 1]`) consistent with `[B1]`.
   - *Iteration 1 -> 2 fix:* Raised the top of the bottom white card (`y = -2.02` -> `-1.65`) after Pass 1 inspection revealed the last line (`O(1).`) sat snugly near the bottom frame border.
2. **`fig:m09_kmp_fallback`** (2 iterations):
   - Renamed label to `fig:m09_kmp_fallback` and tightened outer frame width from `15.8cm` to canonical `15.6cm`.
   - Replaced the ambiguous diagonal arrow with a clean vertical `lmprunedarrow` from mismatch `P[4]` down to `P[2]` under fixed text pointer `i = 4`, paired with an `accentteal` curly brace highlighting `Kept border "AB"` (`T[2..3]` -> `P[0..1]`).
   - *Iteration 1 -> 2 fix:* Added `0.10cm` extra bottom margin below the final green checkmark takeaway.
3. **`fig:m09_trie_vector_pool`** (3 iterations):
   - Increased Level 1 -> 2, Level 2 -> 3, and Level 3 -> 4 vertical spacing to `1.90--1.95cm` (`>= 1.85cm`), offsetting all vertical edge labels (`'a'`, `'o'`, `'t'`) cleanly off the arrow shafts so arrowheads stay completely unobstructed.
   - Resized the dashed `accentteal` highlight tightly around node `2` (`Shared prefix "ca"`, `pass_count = 3`) so it never cuts through `'a'`, `'r'`, or `'t'` labels or arrowheads; shifted tree `+0.30cm` right for comfortable left-margin padding.
   - Updated the right-hand struct panel to `struct Node` with `pass_count`, `end_count`, and `nodes_` (matching Listing 5.4).
   - *Iteration 1 -> 2 -> 3 fixes:* Pass 1 caught a collision between the third bullet (`slots.`) and the `Complexity` divider; moved the divider down to `y = -2.52` and extended the white card bottom to `-4.88` (outer `-5.20`) for balanced breathing room.
4. **`fig:m09_zbox_mirror`** (2 iterations):
   - Built native two-panel page-wide diagram: Top Panel (`"aabxaab"`, `[L=4, R=6]`, `i=5 -> k=1`, `Z[1] = 1 < 2`, `O(1)` reuse) and Bottom Panel (`"aaab"`, `[L=1, R=2]`, `i=2 -> k=1`, red dashed wall at `R=2`, unseen `'b'`, clamping `min(1, 2) = 1`).
   - *Iteration 1 -> 2 fixes:* Pass 1 caught four tight spots — (a) overhead photocopy arc touching the Case 1 header, (b) blue box borders touching index labels `0..6`, (c) bottom lines of both right-hand explanation cards touching card borders, and (d) Case 2 Z-box label nearing wall `R = 2`. Expanded panel heights, raised blue frame tops to clear index numbers, widened the Case 2 explanation card (`6.72cm`), and tightened `Z-Box [L=1, R=2]` cleanly left of wall `R = 2`. Verified 100% spotless on Pass 2.
5. **`fig:m09_manacher_mirror`** (3 iterations):
   - Built native page-wide diagram on `S = "ababab"`, `T = "#a#b#a#b#a#b#"` (`0..12`), active rightmost palindrome centered at `C = 7` spanning `[2C - R = 2, R = 12]` (`P[7] = 5`), symmetric mirror arc `i' = 5 <-> i = 9`, span comparison bars showing `P[5] = 5` spilling 2 cells left of `2` and `i = 9` clamping at red dashed wall `R = 12` to `min(3, 5) = 3`, plus bottom index-decoding key (`start = (i - P[i])/2`, `length = P[i]`).
   - *Iteration 1 -> 2 -> 3 fixes:* Pass 1 caught title-subtitle overlap, `C = 7` touching `idx 7`, the left-edge dashed line crossing `Bar 1`'s text and the `Why Clamp` box, and tight bottom padding in the decoding card. Shortened the main title, separated the subtitle banner cleanly, ended vertical dashed lines cleanly below `Bar 2`, recentered `Bar 1`'s teal label strictly inside `[3.20, 11.77]`, and expanded both lower white cards (`-2.02` and `-6.20`). Verified 100% spotless on Pass 3.
