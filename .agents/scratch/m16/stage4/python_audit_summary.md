# Stage 4 Post-Rewrite Independent Python Math Audit — Module 16 (`m16`)

- **Date:** 2026-12-29
- **Target:** `learning_materials/16.fenwick_and_segment_trees.tex` (revised Stage 3B version)
- **Overall Result:** **36 / 36 checks across 11 suites PASSED** (zero arithmetic, trace, counterexample, or formula errors across all existing and newly authored content).

## Verification Matrix

| Suite | Scope | Status | Verified Identities, Traces, Counterexamples & Exercises |
| :--- | :--- | :---: | :--- |
| **1. Prereqbox & Sec. 1.2** | Prefix/Diff, XOR, `lowbit`, $GL_2(\mathbb{R})$, non-mergeable ops | PASS | `P=[0,3,4,8,10]`, `P[4]-P[1]=7`, `5^9=12`, `12^5=9`, `6&-6=2`, `ceil(log2(1e5))=17`, `(10-5)-2=3 != 7`; $GL_2(\mathbb{R})$ $M_1M_2=\bigl(\begin{smallmatrix}2&1\\1&1\end{smallmatrix}\bigr)$, $(M_1\Delta)M_2=\bigl(\begin{smallmatrix}3&1\\1&1\end{smallmatrix}\bigr) \ne (M_1M_2)\Delta=\bigl(\begin{smallmatrix}4&1\\2&1\end{smallmatrix}\bigr) \ne \Delta(M_1M_2)=\bigl(\begin{smallmatrix}4&2\\1&1\end{smallmatrix}\bigr)$; range median (`55` vs. `51.5`) & distinct count (`3` vs. `4`). |
| **2. Sec. 2.1 Fenwick Pruning, Gap Proof & Linear Build** | $N=8$ tree/table/Fig. 1–2, exhaustive gap proof ($N=1..64$), $N=4$ build | PASS | `bit=[3,5,-1,10,5,9,-3,19]`, `prefix(7)=16`, `add(3,+4) -> (3,14,23)`; fused $N=4$ build `[3,5,-1,10]`; exhaustive covering-bucket set equals `i += lowbit(i)` walk for every $N \in [1, 64]$ and every $x \in [1, N]$. |
| **3. Sec. 2.2 Recursive $4N$ SegTree** | Fig. 3 (`N=6`), `set(3,9)`, $4N-5$ bound, visit bound | PASS | `tree[1..13]` matches Fig. 3 verbatim; `set(3,9) -> v=12:9, v=6:8, v=3:3, v=1:2`; `query(1,4)=1`; $v_{\max}(5)=9, v_{\max}(6)=13, v_{\max}(9)=17, v_{\max}(10)=25$; $R > P/4$ threshold verified for $N=2..200$. |
| **4. Sec. 2.3 Iterative $2N$ SegTree** | Fig. 4, non-commutative strings, wrap-split `tree[1]` | PASS | `["a".."f"]` gives `tree[5..1] = ("ef","cd","ab","cdef","cdefab")`, `query(1,5)="bcde"`; Fig. 4 Range-Min `query(1,5)=1`. |
| **5. Sec. 3.1 Diff BIT & Two-BIT** | $N=6$ range adds at both $p=5$ and $p=6$ | PASS | Six zeros + `add(2,5,+3)` + `add(4,6,+2)` gives $p=5 \implies 5\cdot 5 - 9 = 16$ and $p=6 \implies 6\cdot 2 - (-6) = 18$. |
| **6. Sec. 3.2 Coord. Comp., Inversions & Offline Sweep** | Duplicate-safe inversions & `last_pos` toggle sweep | PASS | `[5,2,5,1] -> 4`, `[5,2,6,1,3] -> 6`, `[400,-50,400,10,-50] -> 6`; offline distinct sweep on `[7,3,7,5,3,9]` gives `Q1=[0,3] -> 3`, `Q2=[2,5] -> 4`, and Ex. 7 `[1,4] -> 3`. |
| **7. Sec. 3.3 BIT Lifting & SegTree Walk** | Zero-gap trace, negative failure, Fig. 5 walk | PASS | Zero-gap `[3,0,0,2,0,4]` (`bit=[3,3,0,5,0,4]`) `lower_bound(4) -> 1-based 4` (`0-based 3`); negative `[5,-4,3,2]` fails at `3` vs. `1`; Fig. 5 `[9,3,2,7,4,8]` gives `find_first(1,5,6)=3` and `find_first(1,5,8)=5`. |
| **8. Sec. 3.4 Seam Closure & Min+Count** | Fig. 6 4-tuple merge, all-negative failure, min+count | PASS | `L=[2,-1] (1,2,1,2) * R=[3,-4] (-1,3,-1,3) = (0,4,0,4)`; `[-5,-2,-8]` returns `-2` (not `0`); min+count `(2,2) * (2,1) = (2,3)`. |
| **9. Sec. 3.5 Lazy Prop, GCD Counterexample & Affine** | Fig. 7, GCD non-distributivity, affine composition | PASS | Fig. 7 `query([2,3])=13`; GCD `[3,5]->[4,6]` (`1->2`) vs. `[2,5]->[3,6]` (`1->3`); affine `(2,3)` then `(5,1)` = `(10,16)` on `[2,5]` (`sum=7`) gives `10*7 + 16*2 = 102`. |
| **10. Worked Examples 4.1–4.6** | All 6 worked examples incl. Bin Packing, `MaxSubNode`, Euler + Two-BIT | PASS | Ex. 4.1 `21`; Ex. 4.2 `6`; Ex. 4.3 shelves `1, 3, 6 (not found)`, final `[4,1,2,3,5,6]`; Ex. 4.4 `tree[1]=(4,4,7,7) -> (-4,1,5,5)`, `best=5`, `[0,3).best=4`; Ex. 4.5 `12`; Ex. 4.6 `+6` on `[4,4]` (`sub(1)=21, sub(0)=33`), `+5` on `[2,4]` (`D=[4,8,-2,4,-12,4]`, `(i-1)D=[0,8,-4,12,-48,20]`, `sub(1)=36, sub(0)=48, sub(2)=8`). |
| **11. Exercises 1–15** | All numerical/trace/debug/twist drills | PASS | Ex. 2 `19`; Ex. 4 $v_{\max}(5,6,9,10)=(9,13,17,25)$; Ex. 5 `tree[1]="rstupq"`, `query(1,5)="qrst"`; Ex. 6 `p=4 -> 18, p=6 -> 28`; Ex. 7 `6` & `3`; Ex. 8 `6` & `5`; Ex. 9 `-10 != -2`; Ex. 10 `(0,5,0,5)`; Ex. 11 `8` vs `3`; Ex. 12 `0 -> 12`. |
