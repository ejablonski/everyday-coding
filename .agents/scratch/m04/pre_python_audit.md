# Pre-Rewrite Python Verification Audit — Module 04 (`m04`)

- **Date:** 2026-12-13
- **Target File:** `learning_materials/04.sequences_and_series.tex` (baseline 34 pages)
- **Result:** **39 / 39 checks PASS** (0 pre-existing arithmetic errors in worked examples, diagrams, or exercise solutions; **2 confirmed C++23 premature-overflow bugs** in `geometric_sum` and exact 64-bit ceilings verified).

## Summary of Verified Suites

1. **Overflow Thresholds & Bit-Width Bounds (9/9 PASS):**
   - `n * (n + 1) <= INT64_MAX` holds at $n = 3{,}037{,}000{,}499$ and overflows at $n = 3{,}037{,}000{,}500$.
   - `n * (n + 1) // 2 <= INT64_MAX` holds at $n = 2^{32} - 1 = 4{,}294{,}967{,}295$ and overflows at $n = 2^{32}$.
   - 32-bit numerator `n*(n+1)*(2n+1)` fits at $n = 1{,}023$ ($2{,}144{,}338{,}944$) and overflows at $n = 1{,}024$ ($2{,}150{,}630{,}400$); exact $\sum_{i=1}^{1024} i^2 = 358{,}438{,}400$.
   - 64-bit `sum_squares`: raw numerator ceiling $n = 1{,}664{,}510$; reduced exact sum ceiling $n = 3{,}024{,}616$.
   - 64-bit `sum_cubes`: exact ceiling $n = 77{,}935$ ($9{,}223{,}193{,}340{,}756{,}366{,}400 \le \text{INT64\_MAX}$); overflows at $n = 77{,}936$.
   - **Confirmed `geometric_sum` premature overflow:** `geometric_sum(1, 2, 62)` exact sum $= 2^{63}-1 = \text{INT64\_MAX}$ (fits), yet $2^{63}$ overflows `int64_t`; `geometric_sum(1, 10, 18)` exact sum $= 1{,}111{,}111{,}111{,}111{,}111{,}111$ (fits), yet $10^{19}$ overflows `int64_t`.
2. **Worked Examples, Diagrams & Inline Calculations (15/15 PASS):**
   - AP $a_{100} = 302$, $S_5 = 55$, first $50$ odd numbers $= 2{,}500$, power sums $n = 1..4$ and $\sum_{i=1}^{5} i^3 = 225$, geometric sum $3+6+12+24+48 = 93$.
   - Fig. 2 ($P = [0,1,4,8,9,14]$, query $[2,4]=10$), Ex. 4.2 ($3 \times 4$ grid `[[1,2,0,3],[4,1,2,1],[2,3,1,4]]`, query $(1,1)\text{--}(2,3) = 12$), telescoping $\sum_{k=1}^{n} \frac{1}{k(k+1)} = \frac{n}{n+1}$ ($n = 3, 99, 999$), Fig. 4 diff array ($[0,3,5,5,2]$).
   - Ex. 4.1 staircase ($N = 15 \to 5$, exact match for $N \in [0, 1000]$), Ex. 4.3 ($166{,}833 + 99{,}500 - 33{,}165 = 233{,}168$), Ex. 4.5 ($P = [0,-2,-2,1,-4,-2,-3]$), Ex. 4.6 ($A = [30, 40, 38, 22, 21]$).
3. **All 14 Exercise Solutions (13/13 PASS):**
   - Ex 1 ($127$, $n=28$), Ex 2 ($410$), Ex 3 ($0, 1$), Ex 4 ($605, 16/3, 70$), Ex 5 ($P = [0,4,2,9,6,11]$, queries $2, 11, 7$), Ex 6 ($3 \times 3$ table, query $= 9$), Ex 7 (exact rational identity for $n \in [1, 50]$ and $175/132$ at $n = 10$), Ex 8 (buggy $[0,5,5,0]$), Ex 10 ($A = [0,4,4,2,2,-2]$), Ex 12 ($A = [7,14,17,16,14]$), Ex 13 ($5, 0, 900$), Ex 14 ($E(n)$ for $n \in [0, 50]$, $E(3) = 56$).
4. **Section 5 Algorithmic Identities (2/2 PASS):**
   - `sum_squares` early-division exactness for $n \in [0, 1000]$.
   - `geometric_sum` exact match against direct summation for $a \in \{-3,0,1,5\}$, $r \in [-3, 3]$, $n \in [-1, 10]$.
