# Stage 4 Independent Python Math Audit — Module 05 (`m05`)

Executed on `2026-12-14` against the revised `learning_materials/05.recursion_and_backtracking.tex` (48 pages, `cpp_checked=14`, 0 errors, 0 warnings). Temporary Python script executed in external scratch directory and deleted immediately.

## Summary
- **Result:** **15/15 suites PASSED** (100% match on all existing and newly added combinatorial tables, Fibonacci exact call counts, Branch-and-Bound trace, Generate Parentheses, Subsets/Subsets II, Permutations/Permutations II node counts, Combinations tail pruning, Palindrome Partitioning, Combination Sum, N-Queens counts/diagonals, and all 14 Pen-and-Paper Exercise solutions).

## Verified Suites
1. **Combinatorial tables & overflow bounds:** $2^n$ ($n \in \{0,3,5,10,15,20\}$), $4! = 24$, $9! = 362{,}880$, $12! = 479{,}001{,}600$, $20! = 2{,}432{,}902{,}008{,}176{,}640{,}000 \le 2^{63}-1 < 21!$.
2. **Binomials & Catalans:** $\binom{4}{2} = 6$, $\binom{6}{3} = 20$, $C_0=1, C_1=1, C_2=2, C_3=5, C_8=1{,}430$.
3. **Runtime estimate:** $2^{100} / 10^9$ seconds $\approx 4.02 \times 10^{13}$ years.
4. **Fibonacci exact call count:** $T(n) = 2F_{n+1} - 1$; $T(4) = 9$ (`fib(2)`: 2, `fib(1)`: 3, `fib(0)`: 2); $F_{51} = 20{,}365{,}011{,}074 \implies T(50) = 40{,}730{,}022{,}147 \approx 4.07 \times 10^{10}$.
5. **Branch-and-Bound 3-worker assignment (`W0:[4,7,12], W1:[6,5,2], W2:[3,5,5]`):** `row_mins = [4, 2, 3]`, `suffix_min = [9, 5, 3, 0]`, leaf 1 $= 14$, leaf 2 $= 11$ (optimal), `W0->T1` pruned at $7 + 5 = 12 \ge 11$, `W0->T2` pruned at $12 + 5 = 17 \ge 11$ (and raw $12 \ge 11$).
6. **Generate Parentheses ($n = 2, 3$) & Ex. 3:** $n = 2 \to$ `["(())", "()()"]`; $n = 3 \to$ 5 strings in lex order; forbidding `"((("` leaves 4 strings (`(()())`, `(())()`, `()(())`, `()()()`).
7. **Subsets II (`[1, 2, 2]`) & Ex. 5 (`[2, 2, 3]`):** `[1, 2, 2]` gives 6 subsets with 2 skips `(1, 2), (0, 2)`; `[2, 2, 3]` gives 6 subsets `[]`, `[2]`, `[2,2]`, `[2,2,3]`, `[2,3]`, `[3]` with 1 skip `(0, 1)`.
8. **Permutations II node counts & Ex. 10 (`[1, 2, 2]`):** `!used[i-1]` vs. `used[i-1]`: `[1, 1, 2]` visits **9 vs. 12** nodes; `[1, 1, 1, 1]` visits **5 vs. 23** nodes; `[1, 2, 2]` emits `[[1,2,2], [2,1,2], [2,2,1]]`.
9. **Combinations Ex. 4.1 `(4, 2)` & Ex. 7 `(7, 4)`:** `combinations(4, 2)` emits all 6 pairs; for `(7, 4)`, root `max_pick = 4` (pruning `5, 6, 7`), after `[1, 3]` `max_pick = 6`.
10. **Palindrome Partitioning Ex. 4.6 (`"aab"`):** `[["a", "a", "b"], ["aa", "b"]]`.
11. **Combination Sum (`[2, 3, 6, 7]`, target 7):** `[[2, 2, 3], [7]]`.
12. **N-Queens counts & 4-Queens:** $Q(1)=1, Q(2)=0, Q(3)=0, Q(4)=2$ (`[1,3,0,2]`, `[2,0,3,1]`), $Q(8)=92$.
13. **Exercises 1, 2, 8, 11, 14:** $2^4 = 16$, $2{,}097{,}152 / 128 = 16{,}384$, `(2*0 - 1) mod 2^64 = 18,446,744,073,709,551,615`, `diag1` range `[0, 6]` (len 7), and $\sum_{k=0}^n k \binom{n}{k} = n \cdot 2^{n-1}$ verified for $n = 1 \dots 10$ (and $0$ at $n = 0$).
