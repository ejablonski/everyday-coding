# Pre-Rewrite Independent Python Math Audit — Module 16 (`m16`)

- **Date:** 2026-12-29
- **Target:** `learning_materials/16.fenwick_and_segment_trees.tex` (40-page Stage-1 baseline)
- **Overall Result:** **10 / 10 baseline verification suites executed** — existing numerical traces verified accurate; **5 pre-existing math/code defects confirmed programmatically** for mandatory Stage-3 remediation.

## Suite Results

| Suite | Scope | Status | Verified Results & Confirmed Pre-Existing Defects |
| :--- | :--- | :---: | :--- |
| **1. Prereqbox & Sec 1.2** | Static prefix/diff, `lowbit`, XOR, non-associative `-`, non-commutative group check | **CONFIRMED DEFECT** | Arithmetic checks pass (`P=[0,3,4,8,10]`, `6&-6=2`, `ceil(log2(1e5))=17`, `5^9=12`, `(10-5)-2=3 != 7`). **Confirmed Scholar `[BLOCKER]`:** Non-commutative invertible $2\times 2$ matrices $M_1=\begin{pmatrix}1&1\\0&1\end{pmatrix}, M_2=\begin{pmatrix}1&0\\1&1\end{pmatrix}, \Delta=\begin{pmatrix}2&0\\0&1\end{pmatrix}$ break BIT update: true $(M_1\Delta)M_2 = \begin{pmatrix}3&1\\1&1\end{pmatrix} \ne (M_1 M_2)\Delta = \begin{pmatrix}4&1\\2&1\end{pmatrix}$. |
| **2. Fenwick Table, Fig. 1 & Ex. 2** | $N=8$ BIT intervals, Fig. 1 `bit[1..8]`, Ex. 2 trace | PASS | Fig. 1 `bit=[3,5,-1,10,5,9,-3,19]`, `prefix(7)=16`, `add(3,+4) -> (3,14,23)`; Ex. 2 `bit=[4,5,5,8,3,10,0,20]`, `add(3,+5) -> (10,13,25)`, `range_sum(2,7)=19`. |
| **3. Two-BIT Identity & Mini-Example** | Algebraic identity + $N=6$ trace ($p=5$ and $p=6$) + 500 randomized tests | PASS | $N=6$ `add(2,5,+3)`, `add(4,6,+2)` gives $p=5: B_1=5, B_2=9 \implies 16$; $p=6: B_1=2, B_2=-6 \implies 18$. Matches brute force across $N \in \{1,2,5,8,17\}$. |
| **4. BIT Binary Lifting & Ex. 4** | Negative-weight failure & Ex. 4 trace | PASS | Negative `[5,-4,3,2]` returns wrong index `3` vs. `1`; Ex. 4 `[2,0,3,1,0,2,1,1]` `lower_bound(7)` returns 1-based `6`. |
| **5. Recursive SegTree, $4N$ & Visit Bounds** | Fig. 2, $v_{\max}(N) \le 4N-5$ ($N=2..200$), query visits $\le 4\lceil\log_2 N\rceil - 1$ ($N=2..39$), Sol. 5(2) threshold | **CONFIRMED DEFECT** | $v_{\max}(5)=9, v_{\max}(6)=13, v_{\max}(9)=17, v_{\max}(10)=25$; all visits $\le 4\lceil\log_2 N\rceil - 1$. **Confirmed Scholar `[BLOCKER]` in Sol. 5(2):** At $N=9$, right half $R = \lfloor 9/2 \rfloor = 4 \ge 3$ yet $P/4 = 4$, so $R \not> P/4$ and $v_{\max}(9)=17 < 18 = 2N$. Exact threshold is $R > P/4$. |
| **6. Iterative $2N$ SegTree & Non-Commutative** | Fig. 3, string concat exhaustive ($N=1..32$), wrap-split `tree[1]`, Ex. 6 | PASS | `tree[1]="cdefab"` confirmed on $N=6$; two-accumulator `query(l,r)` matches `"".join(arr[l:r])` for 100% of slices on $N=1..32$ in $\le \lfloor\log_2 N\rfloor + 1$ iterations; Ex. 6 `query(1,5)=20`. |
| **7. Max Subarray Sum Monoid & Ex. 9** | 4-tuple merge, Ex. 9, all-negative `[-5,-2,-8]` | PASS | $L=(1,2,1,2), R=(-1,3,-1,3) \implies (0,4,0,4)$; Ex. 9 $\implies (0,5,0,5)$; all-negative `[-5,-2,-8]` gives `-2` with `std::optional` identity (while `(0,0,0,0)` would wrongly yield `0`). |
| **8. Lazy Prop Fig. 4, Affine & Ex. 7** | Fig. 4 sum, affine $(2,3)\to(5,1)$, Ex. 7, distributivity failure | PASS | Fig. 4 `query([2,3])=13`; affine `(10, 16)` at $x=4$ yields `56`; Ex. 7 `query([2,4])=19`; Range-Add $+1$ + Range-GCD fails distributivity ($\gcd(3,5)=1 \ne \gcd(2,4)+1=3$). |
| **9. Worked Examples 5.1–5.5 & Ex. 11** | All 5 examples + XOR BIT Ex. 11 | PASS | Ex. 5.1 `21`; Ex. 5.2 `6` inversions; Ex. 5.3 `2`; Ex. 5.4 `12`; Ex. 5.5 `15 -> 21`, root `33`; Ex. 11 `0 -> 12`. |
| **10. C++ Listing Edge-Case Audit** | `SIZE_MAX` wrap in `FenwickTree::add`, Two-BIT $N\times$ overflow | **CONFIRMED DEFECTS** | **Confirmed Programmer/Scholar `[BLOCKER]`:** `SIZE_MAX + 1 == 0 <= n_` triggers infinite loop in `FenwickTree::add` and fails clamping in `prefix_sum`. **Confirmed `[MAJOR]`:** Two-BIT $N \cdot A = 2\times 10^5 \cdot 10^{14} = 2\times 10^{19} > 2^{63}-1$ overflows `int64_t`. |
