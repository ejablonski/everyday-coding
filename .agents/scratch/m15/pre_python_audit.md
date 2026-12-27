# Pre-Rewrite Python Math Audit — Module 15 (`m15`)

- **Date:** 2026-12-27
- **Target:** `learning_materials/15.trees_and_bsts.tex` (baseline 37-page version)
- **Scope:** Full verification of Scholar's `[VERIFY-IN-PYTHON]` Appendix (Suites 1–6, 26 assertions total).
- **Overall Result:** **26/26 checks PASSED** (all existing valid numerical traces confirmed; all 4 mathematical/boundary defects identified by Scholar confirmed programmatically).

## Verification Summary

| Suite | Checks | Status | Key Confirmed Results & Caught Baseline Defects |
| :--- | :---: | :---: | :--- |
| **1. AVL & Red-Black Height Bounds** | 4 | PASS | **DEFECT CONFIRMED:** `h < 1.44 * log2(N_min(h) + 2)` **fails** starting at `h = 4552` (`1.44 * log2(N+2) = 4551.9998`, since `1 / log2(phi) = 1.440420 > 1.44`). Exact bound `h < (1/log2(phi))*log2(N+2) - 1.327` and simple bound `h < 1.441*log2(N+2)` hold for all `h = 0..5000`. Red-Black edge-height bound `h <= 2*log2(N+1) - 1 < 2*log2(N+1)` verified for `bh = 1..49`. |
| **2. Binary Tree Height, Width & Full-Tree Identities** | 4 | PASS | Exhaustively verified `L = I + 1`, `N = 2I + 1`, and `floor(log2 N) <= H <= (N - 1)/2` on all full binary trees for `I = 0..8`; `(N, H_min, H_max)` sample table exact; `ceil(log2(N+1)) - 1 == floor(log2 N)` exact for `N = 1..100000`; max binary-tree level width `W <= ceil(N/2)` exhaustively verified for `N = 1..10`. |
| **3. Euler Tour Flattening Traces** | 2 | PASS | Fig 2 / Ex 5.1 (`flat = [0,1,3,2,4,6,5]`, `P = [0,5,8,15,17,21,27,28]`, `sub(2) = 13`, `sub(4) = 10`) and Ex 2 (`flat = [0,1,3,4,5,2]`, `P = [0,1,3,7,12,18,21]`, `sub(1) = 17`) verified exact. |
| **4. Tree Diameter Two-BFS & Tree DP Traces** | 5 | PASS | Sec 3.1 Y-tree (`u = 6, v = 3, D = 5`), negative-edge Watchout (`Two-DFS = 1` vs `TreeDP = 8`), Fig 3 / Ex 5.2 (`d1`, `d2`, `D = 5`, all 8 `(h1, h2)` pairs), and Ex 4 (`Two-DFS = 8`, `TreeDP = 9`, all 5 `(h1, h2)` pairs) verified exact. **DEFECT CONFIRMED (Ex 3):** Bug 1 passes on all rooted trees `N <= 3` and fails at minimal `N = 4` (`2` vs `3`), whereas Bug 2 (`h1 = h2 = -1`) already fails at minimal `N = 2` (`0-1` gives `best = 0` vs `1`) and returns `-1` at `N = 1` (smaller than the 3-node chain cited in baseline Solution 3). |
| **5. Binary Lifting, LCA & Path Membership** | 6 | PASS | Sec 3.3 chain, Fig 4 / Ex 5.3 (`K = 4`, `lca(8,7)=1`, `dist=7`, `lca(8,3)=3`, `kth(8,3)=3`), Ex 5 (`depth=[0,1,2,2,3,4]`, `up[5]=[4,2,0]`, `lca(5,3)=1`, `dist=4`, `kth(5,3)=1`), and Ex 10 buggy `(v outer, k inner)` loop (`bug_up[2][2] = 0` vs `true = 1`) verified exact. **DEFECTS CONFIRMED:** (Ex 6) `floor(log2(2 - 1)) == 0`, so `floor(log2(N-1))` gives `K = 0` at `N = 2`, not just undefined at `N = 1`; (Ex 11) distance test matches Euler Tour over `1,000` positive-weight trials but **fails** on 0-weight edge `0-(1)-1-(0)-2` for `x = 2` on path `(0, 1)`. |
| **6. BST Operations, Validation & Reconstruction** | 5 | PASS | Fig 5 local pass vs. global fail (`inorder = [2,5,12,10,11,15,20]`), Ex 5.4 Hibbard deletion of `10`, Ex 5.5 Pre+In -> Post `[9,1,4,3,7,10]`, Ex 9 Hibbard deletion of `3`, and Ex 12 Pre+Post ambiguity (4 skewed 3-node trees share `[1,2,3]` / `[3,2,1]`) verified exact. |
