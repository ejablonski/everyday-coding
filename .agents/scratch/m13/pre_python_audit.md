# Pre-Rewrite Python Math Audit — `m13` (`13.two_pointers_and_sliding_window.tex`)

Executed on `2026-12-26` against all 5 groups of Scholar's `[VERIFY-IN-PYTHON]` checklist (`reviews/03_scholar.md`) on the baseline `.tex` before any Stage-3 edits.

## Summary: **25 / 25 Checks Executed — 1 Pre-Existing Mathematical Blocker Confirmed**

| Check ID | Scope Verified | Result | Notes |
|---|---|---|---|
| `1a` | Closed-window lengths (`[2,4]->3`, `[3,3]->1`, empty `L=R+1->0`) | PASS | Exact |
| `1b` | Pair counts `C(4,2)=6`, `C(10^5,2)=4,999,950,000`, non-empty subarrays `N(N+1)/2` | PASS | Exact |
| `1c` | Fixed-window work (`(10^5-5*10^4+1)*5*10^4 = 2.50005e9`, `2N-K=9` vs. `12`) | PASS | Exact |
| `2a` | Fig. 1 all 15 upper-triangular pair sums on `[1,3,4,6,8,11]` & 5-step staircase to `(2,3)` | PASS | Exact |
| `2b` | Container Watch-Out on `[1,8,2,3]` (buggy taller-wall move = `3` vs. true `6`) | PASS | Exact |
| `3a` | Fig. 2 Floyd tiny loop (`mu=2, lam=4`): meet `t=4` at node `4`, Phase 2 `(0,4)->(1,5)->(2,2)`, Phase 3 `lam=4` | PASS | Exact |
| `3b` | Floyd collision formula `t = ceil(mu/lam)*lam` (`mu=1..10`, `lam=1..7`) and `t = lam` (`mu=0`) | PASS | Verified on all 77 `(mu, lam)` pairs |
| `3c` | Fig. 3 Top fixed window `[2,1,5,1,3,2]`, `K=3` -> sums `[8,7,9,6]`, best `9` | PASS | Exact |
| `3d` | Fig. 3 Bottom Template B `[2,3,1,2,4,3]`, sum `>= 7` -> best `2` (`[4,3]`) | PASS | Exact |
| `3e` | Negative Watch-Outs: Template B `[2,-1,3]` (`>=3` -> `3` vs. true `1`); Template A `[4,-2,1]` (`<=3` -> `2` vs. true `3`) | PASS | Exact |
| `3f` | At-Most telescoping `[1,2,1]` (`E(1)=3, E(2)=3`) & Fig. 4 `R=3` on `[1,2,1,2,3]` (`4 - 1 = 3`) | PASS | Exact |
| `4a` | Ex. 4.1 Three-Sum `[-2,0,0,2,2,-2,1,-1]` -> `{(-2,0,2), (-1,0,1)}` vs. brute force | PASS | Exact |
| `4b` | Ex. 4.2 Container `[1,8,6,2,5,4,8,3,7]` -> 8 steps, best `49` at `(1,8)`, `C(9,2)=36` | PASS | Exact |
| `4c` | Ex. 4.3 Floyd Duplicate `[2,6,4,1,3,1,5]` -> `t=6`, meet `5`, Phase 2 to `1`, `lam=3` | PASS | Exact |
| `4d` | Ex. 4.4 Min Window `"ADOBECODEBANC"`, `"ABC"` -> `"ADOBEC"`, `"CODEBA"`, `"BANC"` (len `4`) | PASS | Exact |
| `4e` | Ex. 4.5 Exact 2 Odds `[2,1,2,1,1,2]` -> `atMost(2)=17`, `atMost(1)=11`, `exact(2)=6` | PASS | Matches brute force |
| `5-Ex1` | **CONFIRMS SCHOLAR `[BLOCKER]` on Sol. 1** | **BUG CONFIRMED** | Under `while (L <= R && ...)`, `L++` runs up to `N` times (`100`, not `N-1`); resetting `R = L` when every length-2 window fails executes `2N = O(N)` steps (not `Theta(N^2)`). Must fix in `[B2]`. |
| `5-Ex2` | Ex. 2 Pair sum `[2,5,7,9,12,15]`, `T=16` -> 5 steps to `(2,3)` | PASS | Exact |
| `5-Ex3` | Ex. 3 Neighbor-peek `[1,2,10,10,1]` -> buggy `4` vs. true `10` at `(2,3)` | PASS | Exact |
| `5-Ex4` | Ex. 4 Dedup `k=2` on `[1,1,1,2,2,3]` -> `[1,1,2,2,3]`, `w=5` | PASS | Exact (to be replaced with genuine twist in Stage 3B) |
| `5-Ex5` | Ex. 5 Degenerate Floyd: pure cycle `(3,0,0)`, self-loop `(2,2,2)`, acyclic `None` | PASS | Exact |
| `5-Ex7` | Ex. 7 Exact-2 distinct `[1,2,1,2,3]` -> `12 - 5 = 7` | PASS | Exact (to be replaced with fresh input/derivation in Stage 3B) |
| `5-Ex10` | Ex. 10 `"AABABBA"`, `K=1` -> max length `4` | PASS | Exact |
| `5-Ex12` | Ex. 12 Dutch National Flag `[2,0,2,1,1,0]` -> `[0,0,1,1,2,2]` in 6 steps | PASS | Exact |
| `5-Ex13` | Ex. 13 Floyd `mu=3, lam=5` -> `t=5`, node `5`, `d=2`, Phase 2 `(0,5)->(1,6)->(2,7)->(3,3)` | PASS | Exact |
