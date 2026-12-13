# Post-Rewrite Independent Python Math Audit — Module 04 (`m04`)

- **Date:** 2026-12-13
- **Target File:** `learning_materials/04.sequences_and_series.tex`
- **Automated Gate:** `verify_learning_materials.py --strict-dir --cpp --pdf` $\implies$ **0 errors, 0 warnings, `cpp_checked=5`**.
- **Interactivity Grep:** **0 hits** outside exempt Further Reading external-site description (`Brilliant.org`).
- **Python Verification Result:** **45 / 45 suites PASS, 0 FAIL**.

## Verified Suites

1. **Overflow Ceilings & Bit-Width Bounds (6/6 PASS):**
   - `n*(n+1)` max `int64_t` $= 3{,}037{,}000{,}499$; `sum_first_n` max `int64_t` $= 4{,}294{,}967{,}295$ ($2^{32}-1$).
   - 32-bit `sum_squares` numerator overflows at $n = 1{,}024$ (exact sum $= 358{,}438{,}400$).
   - 64-bit `sum_squares` ceiling $= 3{,}024{,}616$; 64-bit `sum_cubes` ceiling $= 77{,}935$.
2. **Section 2 Formulas, Derivations & New Subsections (14/14 PASS):**
   - Sec 2.1: Health-check AP ($a_1=12, d=7, x=250 \implies n=35$); decreasing AP ($a_1=20, d=-3$: $x=2 \implies n=7$, $x=23$ rejected).
   - Sec 2.2: Gauss sum $1..100 = 5{,}050$, $S_5 = 55$, first 50 odd numbers $= 2{,}500$.
   - Sec 2.3: $8 \times 8$ chessboard squares $= 204$; $\sum_{i=1}^{10}(2i^2+3i) = 935$; Nicomachus $\sum_{i=1}^{n} i^3 = (\frac{n(n+1)}{2})^2$ for $n=1..20$ ($n=4 \implies 100 = 10^2$).
   - Sec 2.4: Iterative doubling trace ($a=1, r=3, n=4 \implies 121$); `geometric_sum(1, 2, 62) == INT64_MAX`, `geometric_sum(1, 10, 18) == 1'111'111'111'111'111'111`; exhaustive grid $a \in \{-3,0,1,5\}, r \in [-3,3], n \in [-1,11]$; $3+6+12+24+48 = 93$.
   - Sec 2.5: Alternating infinite trace partial sums $8, 4, 6, 5, 5.5, 5.25, 5.375 \to 16/3$.
   - Sec 2.6: Arithmetico-geometric closed form verified for $n=1..10, r \in \{2, 3, -2, 1/2\}$; $\sum_{i=1}^{3} i \cdot 2^i = 34$; $\sum_{i=1}^{\infty} i/2^i = 2$.
   - Sec 2.7: Harmonic power-of-two grouping bounds $\frac{k}{2}+1 \le H_{2^k} \le k+1$ verified for $k = 0..6$.
3. **Section 3 Patterns & Diagrams (8/8 PASS):**
   - Fig 2 1D Prefix Sum ($P = [0,1,4,8,9,14]$, query $[2,4]=10$).
   - Sec 3.2 Prefix XOR ($A=[3,5,2,7] \implies P_\oplus=[0,3,6,4,3]$, query $[1,3]=0$) & `product_except_self({2,0,4}) = {0,8,0}`.
   - Sec 3.3 Prefix + HashMap figure ($A=[3,-2,2,1,-1,3], K=3 \implies 7$ subarrays).
   - Sec 3.5 Telescoping: $\sum_{k=1}^{99} \frac{1}{\sqrt{k}+\sqrt{k+1}} = 9$; $\sum_{k=1}^{3} k\cdot k! = 23 = 4!-1$; $\sum_{k=1}^{n} \frac{1}{k(k+1)} = \frac{n}{n+1}$ ($n=3, 99$).
   - Sec 3.6 1D Diff Array figure ($[0,3,5,5,2]$).
4. **Section 4 Worked Examples (5/5 PASS):**
   - Ex 4.1: Staircase $N=15 \implies 5$, $N=17 \implies 5$.
   - Ex 4.2: $3 \times 4$ grid query $(1,1)\text{--}(2,3) = 12$.
   - Ex 4.3: Multiples of 3 or 5 below $1{,}000 = 233{,}168$.
   - Ex 4.4: $A = [2,-2,3,-1,-2,2], K=0 \implies 6$ zero-sum subarrays, max length $5$.
   - Ex 4.6: Non-zero base diff array $\implies [30,40,38,22,21]$.
5. **Section 5 & All Exercises (12/12 PASS):**
   - `sum_squares_mod(n, mod)` verified against exact Python integers up to $n = 10^{18}$ for prime & composite moduli ($1, 2, 3, 6, 12, 10^9+7$).
   - Ex 1 ($127, n=28$), Ex 2 ($410$), Ex 4 ($605, 16/3, 70$), Ex 5 ($P=[0,4,2,9,6,11]$, queries $2,11,7$), Ex 6 (`[3], 3` and `[5], 0`), Ex 7/2D Prefix ($9$), Ex 8/Stride-2 telescoping ($175/132$ at $n=10$), Ex 11 ($3 \times 3$ 2D Diff Array $\implies [[2,2,0],[2,5,3],[0,3,3]]$), Ex 12 ($B=[1,0,1,1,0,0,1] \implies$ length $6$), Ex 13 ($5, 0, 900$), Ex 14 ($E(n)$ for $n=0..29$, $E(3)=56$).
