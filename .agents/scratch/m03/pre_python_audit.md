# Pre-Rewrite Python Math Audit — `m03` (`learning_materials/03.number_theory.tex`)

**Date:** 2026-12-11  
**Baseline C++23 Check:** `verify_learning_materials.py --cpp` passed (`cpp_checked=8`, 0 errors, 0 warnings).

## Verification Results (Scholar `[VERIFY-IN-PYTHON]` Groups 1–6)

| Group | Scope | Result | Verified Values / Bugs Caught |
|---|---|---|---|
| **Group 1** | Sec 2 formulas & examples (`36`, `360`, `12`, `18`, `28`, perfect numbers $\le 10^4$) | **PASS** | `divisors(36)` = 9 elements; $\tau(12)=6$, $\sigma(12)=28$; $\sigma(28)=56$; perfects $\le 10^4$ = `[6, 28, 496, 8128]`. |
| **Group 2** | Sec 3 GCD/LCM traces (`(24, 36)`, `(8, 15)`, `(252, 105)`) | **PASS** | Trace `[(252, 105), (105, 42), (42, 21), (21, 0)]`; $\operatorname{lcm}(252, 105) = 1{,}260$. |
| **Group 3** | Sec 4 Totient traces (`9`, `12`, `72`, `2^3`, Gauss sum on `6`) | **PASS** | $\phi(9)=6$, $\phi(12)=4$ (`[1, 5, 7, 11]`), $\phi(72)=24$, $\phi(8)=4$, $\sum_{d\mid 6}\phi(d)=6$. |
| **Group 4** | Sec 5 Sieve traces & estimates | **1 BUG CAUGHT** | Primes $\le 30$ = 10 primes; $\ln\ln(10^3) = 1.9326$, $\ln\ln(10^6) = 2.6258$, $\ln\ln(10^9) = 3.0313$; exact Eratosthenes marks at $N=10^7$ = `22,850,051`. **BUG CONFIRMED (L914):** $\lfloor \log_2(10^7) \rfloor = 23$ ($2^{23} = 8{,}388{,}608 \le 10^7 < 16{,}777{,}216 = 2^{24}$), NOT `24`. |
| **Group 5** | Sec 6 Worked Examples (6.1–6.6) | **PASS** | Ex 6.1 (`100`: 9 divisors), Ex 6.2 (`180`: $\tau=18, \sigma=546$), Ex 6.3 (`(198, 84)`: $\gcd=6, \operatorname{lcm}=2772$), Ex 6.4 (`60`: $\phi=16$, exact 16 coprimes), Ex 6.5 (`[50, 70]`: starts `{2:50, 3:51, 5:50, 7:56}`, survivors `[53, 59, 61, 67]`), Ex 6.6 (`90`: $2^1 \cdot 3^2 \cdot 5^1$). |
| **Group 6** | Exercises 1–14 solutions | **PASS** | All numerical solutions verified: `51=3*17`, $\tau(360)=24, \sigma(360)=1170$, $\tau(1..9)=[1,2,2,3,2,4,2,4,3]$, $\phi(36)=12$, `46340^2 <= 2^31-1 < 46341^2`, smallest prime $p$ with $p^2 > 2^{31}-1$ is `46349`, `[20, 35]` survivors `[23, 29, 31]`, $\operatorname{lcm}(18,24,30)=360$, $\gcd(273,117)=39$, $\phi(1000)=400$, zero/one edge cases, $6k \pm 1$ for all primes $5 \le p \le 10^4$. |

## Additional Practical Bounds Verified for Stage 3
- **Divisor maxima $\tau(n)$:**
  - $n = 83{,}160 \le 10^5 \implies \tau(n) = 128$
  - $n = 720{,}720 \le 10^6 \implies \tau(n) = 240$
  - $n = 735{,}134{,}400 \le 10^9 \implies \tau(n) = 1{,}344$
  - $n = 963{,}761{,}198{,}400 \le 10^{12} \implies \tau(n) = 6{,}720$
- **Distinct prime factor maxima $\omega(n)$:**
  - $n \le 10^9 \implies \omega(n) \le 9$ (product of first 9 primes $= 223{,}092{,}870$)
  - $n \le 10^{18} \implies \omega(n) \le 15$ (product of first 15 primes $= 614{,}889{,}782{,}588{,}491{,}410$)
