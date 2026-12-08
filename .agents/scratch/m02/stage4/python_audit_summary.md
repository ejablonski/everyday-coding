# Stage 4 Post-Rewrite Python Math Audit — `m02` (`learning_materials/02.modular_arithmetic.tex`)

- **Date:** 2026-12-08
- **Scope:** Full independent Python verification of every existing and newly added/modified numerical trace, formula identity, worked example (4.1–4.5), and exercise solution (Ex 1–14) in the Stage 3B rewritten chapter (`50` pages).
- **Result:** **16 / 16 check suites PASSED (0 failures).**

## Verified Suites
1. **Integer Limits & Standard Moduli (`1.limits_and_moduli`):** PASS — $2^{31}-1$, $2^{63}-1$, $2^{64}-1$, $\lfloor\sqrt{2^{63}-1}\rfloor = 3{,}037{,}000{,}499$, $\lfloor\log_2(10^{18})\rfloor = 59$, primality and overflow bounds of $10^9+7$ and $998{,}244{,}353 = 119\cdot 2^{23} + 1$.
2. **Sec 1.1 Hook (`new1.sec1_1_tuesday`):** PASS — $10{,}000 = 1{,}428 \times 7 + 4$ (Tuesday $+ 4 =$ Saturday).
3. **Sec 1.2 Hook (`new2.sec1_2_factorial`):** PASS — $20! = 2{,}432{,}902{,}008{,}176{,}640{,}000 < 2^{63}-1 < 21!$.
4. **Sec 2.1 Bucket Splitting & Division (`new3.sec2_1_buckets`):** PASS — Halving $[2] \pmod 4$ splits $\{2,6,10,14\} \to \{1,3,1,3\}$; multiplying $[3] \pmod 7$ by $2^{-1} = 4$ maps $\{3,10,17,24\} \to \{5,5,5,5\}$; $(14/2) \bmod 4 = (14 \bmod 8)/2 = 3$.
5. **Sec 2.4 Linear Congruence & $p$-adic Valuation (`new4.sec2_4_frog_padic`):** PASS — Frog jumps $0 \to 6 \to 12 \to 3 \to 9 \to 0 \pmod{15}$; $6x \equiv 9 \pmod{15} \implies \{4, 9, 14\}$; $p$-adic product $(3 \cdot 14 / 7) \bmod 7 = 6$.
6. **Sec 2.5 Batch & Montgomery's Trick (`new5.sec2_5_montgomery`):** PASS — `[2, 3, 5, 2] mod 7` prefix products `[2, 6, 2, 4]`, $4^{-1} \equiv 2 \pmod 7$, backward running inverses `[4, 6, 4, 2]`, recovered inverses `[4, 5, 3, 4]`; `batch_inverses_1_to_n(6, 7) == [0, 1, 4, 5, 2, 3, 6]`.
7. **Sec 2.8 Euler Riddle & Multiplicative Order (`new6.sec2_8_euler_ord`):** PASS — $7^{7^7} \bmod 10 = 3$ ($\phi(10) = 4, 7^7 \equiv 3 \pmod 4, 7^3 \equiv 3 \pmod{10}$); $\operatorname{ord}_{100}(7) = 4 \mid \phi(100) = 40$.
8. **Sec 2.9 ISBN-10 & Tiny-Prime RSA (`new7.sec2_9_isbn_rsa`):** PASS — ISBN-10 `0-306-40615-2` weighted sum $= 132 \equiv 0 \pmod{11}$, last-two-digit swap shifts sum by $-3 \not\equiv 0 \pmod{11}$; RSA $p=3, q=11, n=33, \phi(33)=20, e=3, d=7, M=4 \to C=31 \to M=4$.
9. **Sec 3.2 Prefix-Sum Longest Subarray (`new8.sec3_2_prefix_longest`):** PASS — `[4, -9, 2, 5, -3], K = 5` has $P = [0, 4, -5, -3, 2, -1]$, remainders `[0, 4, 0, 2, 2, 4]`, longest divisible subarray `[-9, 2, 5, -3]` (length $4$, sum $-5$).
10. **Sec 3.3 Cycle Lollipop (`new9.sec3_3_lollipop`):** PASS — $f(x) = (x^2 + 3) \bmod 11, x_0 = 0$: $0 \to 3 \to 1 \to 4 \to 8 \to 1$ ($\mu = 2, \lambda = 3$), $x_{100} = x_{10^9} = x_4 = 8$.
11. **Exercise 7 — Cycle Skipping (`new10.ex7_cycle`):** PASS — $x_{t+1} = (2x_t + 1) \bmod 14, x_0 = 0$: $0 \to 1 \to 3 \to 7 \to 1$ ($\mu = 1, \lambda = 3$), $x_{1002} = x_3 = 7$ (verified by direct 1002-step simulation).
12. **Example 4.1 — Non-Coprime Power Tower (`new11.ex4_1_tower`):** PASS — $2^{3^{100}} \bmod 12 = 8$ ($\phi(12) = 4, 3^{100} \equiv 1 \pmod 4, 2^{4+1} \equiv 8 \pmod{12}$; cross-checked with exact $2^{3^{10}}, 2^{3^{12}} \bmod 12 = 8$).
13. **Example 4.4 — Non-Coprime Server CRT (`new12.ex4_4_crt`):** PASS — $(5 \bmod 6, 7 \bmod 10) \implies 17 \pmod{30}$; $+ (5 \bmod 9) \implies 77 \pmod{90}$; $+ (4 \bmod 9) \implies$ inconsistent.
14. **Exercise 10 — Non-Coprime Cargo Drones (`new13.ex10_drones`):** PASS — $(4 \bmod 6, 2 \bmod 8) \implies 10 \pmod{24}$.
15. **Examples 4.2, 4.3, 4.5 (`14.ex4_2_4_3_4_5`):** PASS — $2^{19} \bmod 13 = 11$; `ext_gcd(17, 43) == (1, -5, 2)` ($17^{-1} \equiv 38 \pmod{43}$, 5 loop steps); repunit $R_6 = 111{,}111 = 7 \times 15{,}873$.
16. **Remaining Exercises (`14.exercises_remaining`):** PASS — Exercises 1–6, 8, 9 (incl. `001` zero-padding for $3^{10^{15}} \bmod 1000$), and 11–14 all verified against exact Python arithmetic.
