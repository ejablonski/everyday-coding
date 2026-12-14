# Pre-Rewrite Python Math Audit — Module 05 (`m05`)

Executed on `2026-12-14` against `learning_materials/05.recursion_and_backtracking.tex` using Scholar's `[VERIFY-IN-PYTHON]` checklist (temporary script run in external scratch directory and deleted immediately).

## Summary
- **Checks Run:** 23
- **Existing Document Math:** 22/22 existing numerical claims verified, **1 pre-existing soundness bug confirmed** (Ex. 9(1) negative-number pruning), plus **1 Stage-1 expansion claim corrected** before entering the Revision Brief (`used[i-1]` on `[1, 1, 1, 1]` visits **23** nodes, not $2^4 = 16$).

## Detailed Results

| # | Check | Status | Verified Output / Note |
|---|---|---|---|
| 1 | $2^n$ table ($n \in \{0,3,5,10,15,20\}$) | PASS | `{0: 1, 3: 8, 5: 32, 10: 1024, 15: 32768, 20: 1048576}` |
| 2 | $n!$ values ($9!, 12!$) | PASS | `9! = 362,880`, `12! = 479,001,600` |
| 3 | `int64_t` factorial overflow | PASS | `20! = 2,432,902,008,176,640,000 <= 2^63 - 1 < 21!` |
| 4 | Binomial $\binom{4}{2}, \binom{6}{3}$ | PASS | `6`, `20` |
| 5 | Catalan $C_n$ ($n \in \{0,1,2,3,8\}$) & $2^6, 2^{16}$ | PASS | `{0: 1, 1: 1, 2: 2, 3: 5, 8: 1430}`, `64`, `65,536` |
| 6 | Tree node counts ($n = 3$) | PASS | Binary = `15`, Permutation = `16`, Repetition leaves = `27` |
| 7 | Naive `fib(4)` call counts | PASS | `fib(4) = 3`, total calls = `9` ($2F_5 - 1$), freq `{4:1, 3:1, 2:2, 1:3, 0:2}` |
| 8 | Generate Parentheses ($n = 2$) | PASS | Leaves `["(())", "()()"]`, pruned branches = `5` |
| 9 | Generate Parentheses ($n = 3$) | PASS | `["((()))", "(()())", "(())()", "()(())", "()()()"]` |
| 10 | Subsets `[1, 2]` visit orders | PASS | Include/exclude `[[], [2], [1], [1, 2]]` vs. `start`-loop `[[], [1], [1, 2], [2]]` |
| 11 | Subsets II `[1, 2, 2]` | PASS | 6 unique subsets `[[], [1], [1, 2], [1, 2, 2], [2], [2, 2]]`; skipped `(start, i)` = `[(1, 2), (0, 2)]` |
| 12 | Permutations `[1, 2, 3]` | PASS | 6 orderings in lexicographical order |
| 13 | Permutations II `[1, 1, 2]` & `!used` vs. `used` | **CORRECTION** | Output `[[1, 1, 2], [1, 2, 1], [2, 1, 1]]` verified. Node counts: `[1, 1, 2]` visits **9** (`!used`) vs. **12** (`used`); `[1, 1, 1, 1]` visits **5** (`!used`, $n+1$) vs. **23** (`used`, NOT $2^4 = 16$). Use exact verified counts `9 vs. 12` and `5 vs. 23` in Stage 3B! |
| 14 | Combinations tail pruning ($0 \le k \le n \le 6$) | PASS | Exact $\binom{n}{k}$ match for all $0 \le k \le n \le 6$; `combos(3, 5) == []` |
| 15 | N-Queens $Q(1,2,3,4,8)$ & diagonal IDs | PASS | `Q(1)=1, Q(2)=0, Q(3)=0, Q(4)=2` (`[1,3,0,2]`, `[2,0,3,1]`), `Q(8)=92` |
| 16 | Ex. 1 `power(2, 4)` | PASS | `16`, 5 live stack frames (depth $d = 4$ edges) |
| 17 | Ex. 2 stack depth | PASS | `2,097,152 / 128 = 16,384` |
| 18 | Ex. 4 missing `pop_back()` on `[1, 2]` | PASS | `[[], [1], [1, 2], [1, 2, 2]]` |
| 19 | Ex. 7 `combinations(6, 4)` at size 1 | PASS | `max_pick = 4` |
| 20 | Ex. 8 unsigned underflow (`2*0 - 1`) | PASS | `18,446,744,073,709,551,615` (`2^64 - 1` on 64-bit) |
| 21 | Ex. 11 `diag1` shift ($n = 4$) | PASS | `0 - 3 = -3`; shifted range `[0, 6]`, length `7` |
| 22 | Ex. 14 $\sum_{k=0}^n k \binom{n}{k}$ ($n = 0 \dots 10$) | PASS | Matches $n \cdot 2^{n-1}$ for $n \ge 1$; for $n = 0$, sum is `0` (pairing needs $n \ge 1$) |
| 23 | Ex. 9(1) negative-number pruning check | **BUG CONFIRMED** | `nums = [-5, -3]`, $T = -8$: root `current_sum = 0 > -8` prunes the valid subset `[-5, -3]`. Must restrict prompt to positive integers or explain failure on negatives. |
