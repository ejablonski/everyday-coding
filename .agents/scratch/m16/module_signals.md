# Module 16 (`m16`) Signals Extracted from `learning_materials/00.problem_solving_guide.tex`

## 1. Input-Shape Router (`fig:input_router`)
- **Row 4 (Dynamic 1D Array / Live Range Queries):** `\modlink{m16}{Mod.~16}` — `Live BIT / SegTree` (L320)
- **Row 6 (Rooted Tree / Hierarchy):** `\modlink{m16}{Mod.~16}` — `Live Subtree BIT / Lazy Seg` (L337)

## 2. Goal D Yes/No Ladder (`fig:goal_count_query`)
- **D3 (Invertible range updates/queries):** `\modlink{m16}{Mod.~16}` (Fenwick Tree / BIT, Two-BIT range add+sum, inversions, BIT Binary Lifting) (L508)
- **Fallback (All NO):** Non-invertible (`min`/`max`/`gcd`), range assign, or live subtrees -> `\modlink{m16}{Mod.~16}` (SegTree/Lazy; + `\modlink{m15}{Mod.~15}`) (L512)

## 3. Constraint Sieve & False-Friends Disambiguation
- **Constraint Sieve ($N = 10^5$ optimization):** Includes Segment Tree (`\modlink{m16}{Mod.~16}`) among $O(N \log N)$ survivors (L555).
- **False-Friends (L582):** `Static Prefix/Euler vs. Live BIT/SegTree` — *Are mutations interleaved live with queries?* -> `\modlink{m16}{Mod.~16}` (Fenwick BIT for $+$/$\oplus$; SegTree/Lazy for `min`/assign) vs. `\modlink{m04}{Mod.~04}` (Prefix/Diff) or `\modlink{m15}{Mod.~15}` (Static Euler Tour).
- **Worked Cold-Start Walkthrough (L639–644):** Live subtree raises & subtree sum queries -> `\modlink{m15}{Module~15}` (Euler Tour) + `\modlink{m16}{Module~16}` (Two-BIT or Lazy Segment Tree).

## 4. Symptom-First Problem Signal Index (L752–756)
- `"point update + range sum / XOR"`, `"inversions"` | Invertible live range queries or rank frequencies. | **Fenwick Tree (BIT)** | `\modlink{m16}{Mod.~16}`
- `"range add + point / range sum" (live)` | Dynamic difference array ($1$ BIT or Two-BIT). | **Difference / Two-BIT** | `\modlink{m16}{Mod.~16}`
- `"$K$-th smallest in dynamic multiset"`, `"prefix >= K"` | Walk descending powers of $2$ on frequency BIT. | **BIT Binary Lifting ($O(\log N)$)** | `\modlink{m16}{Mod.~16}`
- `"point update + range min / max / gcd / max subarr"` | Arbitrary associative monoid (non-invertible). | **Iterative $2N$ Segment Tree** | `\modlink{m16}{Mod.~16}`
- `"range add/assign + range min/sum"`, `"live subtree"` | Interleaved range edits and queries (or Euler Tour). | **Lazy Segment Tree ($4N$)** | `\modlink{m16}{Mod.~16}`

## 5. Module Registry, Complexity Reference & Glossary
- **Module Registry (L868):** `16. Fenwick & Segment Trees` — $1$-based BIT (`i & -i`), Two-BIT, BIT binary lifting, $2N$/$4N$ Segment Trees, custom monoids, Lazy Propagation.
- **Complexity Reference (L932–934):**
  - `Fenwick Tree / Two-BIT` | $O(N)$ / $O(\log N)$ | $O(N)$ | Dynamic sums/XORs, inversions, or range-add + sum.
  - `BIT Binary Lifting` | $O(\log N)$ | $O(N)$ | $K$-th order statistic on non-negative frequency BIT.
  - `Segment Tree (2N/4N/Lazy)` | $O(N)$ / $O(\log N)$ | $O(N)$ | Any associative monoid or interleaved range updates/queries.
- **Glossary (L962, L973, L975):** Fenwick Tree (BIT) / Segment Tree / Lazy Propagation (`apply`/`push`/`pull`); $\oplus$, $\operatorname{lowbit}(i)$, $\text{bit}[i]$, $(S, \oplus, e)$, $\text{lazy}[v]$.
- **Triage Practice P11 (L1064, L1066):** Live point update + range `min` -> **Iterative $2N$ Segment Tree** (`min` has no inverse, so Fenwick BIT fails).
