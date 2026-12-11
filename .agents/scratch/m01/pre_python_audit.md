# Pre-Rewrite Python Math Audit — `m01` (`01.combinatorics_permutations.tex`)

**Date:** 2026-12-11
**Result:** **42 / 42 PASS** (0 baseline arithmetic/formula errors; all pre-existing defects are missing preconditions, prose/code disconnects, complexity inaccuracies, or C++ overflow/UB hazards).

## Verified Suites (Scholar `[VERIFY-IN-PYTHON]` Appendix)
1. **Prereqbox & Sec 1 (7/7 PASS):**
   - `10! = 3,628,800`; `20! < 2^63 - 1 < 21!`
   - `\sum_{i=1}^4 i^2 = 30`; `7! / 4! = 210`; `26^3 * 10^2 = 1,757,600`
   - `\lceil 13/12 \rceil = 2`, `\lceil 25/12 \rceil = 3`
   - 3-digit integers in `[100, 999]` with at least one `7` = `900 - 648 = 252`
2. **Sec 2 (4/4 PASS):**
   - `P(10, 3) = 720`; `"MISSISSIPPI"` = `11! / (4! 4! 2! 1!) = 34,650`
   - Derangements `D_0..D_5 = [1, 0, 1, 2, 9, 44]` verified across brute-force fixed-point count, recurrence `(n-1)(D_{n-1}+D_{n-2})`, and PIE closed form
   - Factoradic 14th permutation (`k = 13`) of `{1, 2, 3, 4}` = `3142`
3. **Sec 3 Identities & Counts (9/9 PASS):**
   - `C(4,2) = 6`, `C(5,2) = C(5,3) = 10`
   - Vandermonde, Hockey-Stick, and Binomial Theorem verified exhaustively over `0 <= n, m <= 10`
   - Stars & Bars `C(7+3-1, 3-1) = 36` vs. distinct-items `3^7 = 2,187`
   - PIE `[1, 60]` divisible by `2, 3, 5`: `44` (coprime count `16`)
   - Catalan `C_0..C_6 = [1, 1, 2, 5, 14, 42, 132]` across recurrence, `C(2n,n) - C(2n,n-1)`, and `C(2n,n)/(n+1)`
   - Stirling 2nd kind & Bell: `S(3,1..3) = [1, 3, 1]`, `B_3 = 5`, `S(4,2) = 7`, `B_10 = 115,975`; PIE closed form matches DP for all `1 <= k <= n <= 8`
   - Lattice paths `(0,0) -> (3,2) = C(5,3) = 10`
4. **Sec 4 & Sec 5 Worked Examples (7/7 PASS):**
   - Unsigned Stirling 1st kind `c(n, k)` matches brute-force left-to-right maxima counts for `n = 1..7`; `c(3, 1..3) = [2, 3, 1]`, `c(4, 2) = 11`
   - Ex 5.1 committee = `881` (`1287 - 56 - 350`); Ex 5.2 `D_4 = 9`; Ex 5.3 `C_3 = 5`; Ex 5.4 `C(9,2) = 36`; Ex 5.5 PIE `[1,100]` div by `2, 3` = `67`; Ex 5.6 `c(4,2) = 11`
5. **Exercises 1–14 Solutions (14/14 PASS):**
   - Ex 1 (`15, 8, 3250`), Ex 2 (`1, 1, 3; 1, 6`), Ex 3 (`2341`, trap `2413`), Ex 4 (`55, 36`), Ex 5 (`22`, coprime `8`), Ex 6 (`5, 14`)
   - Ex 7 buggy Stirling DP (`dp[0][k]=1` + missing `j` factor) exact trace: `dp[1][1]=2, dp[2][1]=dp[2][2]=2, dp[3][1]=2, dp[3][2]=4`
   - Ex 8 32-bit signed `int` overflow first occurs at `i = 13` (`12! * 13 = 6,227,020,800 > 2^31 - 1`)
   - Ex 9 (`84, 24, 7`), Ex 10 buggy `dfs(1, 3, 2)` returns `[[1, 2]]` vs. fixed `[[1, 2], [1, 3], [2, 3]]`
   - Ex 11 (`35, 18, 17`), Ex 12 (`D_5 = 44`, `|1/e - 44/120| = 0.001213 < 0.0013`), Ex 13 (`1, 1, 0, 1, 0, 0, 1, 0`), Ex 14 (`[1, 4, 10, 20] = C(n+1, 3)`)
6. **Expansion Preview Check (1/1 PASS):**
   - Upper-bounded Stars & Bars (`x1 + x2 + x3 = 10`, `0 <= xi <= 4`): brute-force `6` == PIE `C(12,2) - 3*C(7,2) + 3*C(2,2) = 66 - 63 + 3 = 6`.
