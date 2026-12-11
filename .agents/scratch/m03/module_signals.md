# Extracted `00.problem_solving_guide.tex` Signals & Registry Rows for `m03` (`03.number_theory.tex`)

## Input-Shape & Goal Decision Ladders
- **L301 (Input-Shape Router pill):** `Mod. 03` — Sieves, GCD, $\phi(N)$
- **L422 (Goal B1 — Periodicity/Patterns):** Primes/GCD/LCM $\to$ `Mod. 03`
- **L476 (Goal C2 — Counting Primes/Divisors):** `Mod. 03` (Sieve of Eratosthenes, Segmented Sieve, SPF Factorization, Euler's $\phi(N)$)

## Constraint Sieve & False Friends
- **L522 (Monotonicity warning):** Repeating periods and divisors (`Mod. 02` / `Mod. 03`) often flip `T -> F -> T` — test divisors or iterate $k$ directly instead of Binary Search on Answer.
- **L547 ($N \le 10^6$):** $O(N \log N)$ or $O(N)$ — Sieves (`Mod. 03`).
- **L548 ($N \le 10^8$):** $O(N)$ (tiny constant) — simple sieve (`Mod. 03`).
- **L557 ($N = 10^{12}$ or $R = 10^{12}, R - L \le 10^6$):** $O(\sqrt{N})$ divisors / Segmented Sieve (`Mod. 03`).
- **L577 (False Friends):** Binary Search on $k$ vs. Testing periods/divisors (`Mod. 02` / `Mod. 03`: Iterate $k$ or test divisors of $N$).
- **L610 & L620 (Worked Cold-Start Walkthrough):** Testing divisors of $N$ via `Mod. 03` takes $O(N \cdot d(N))$ where $d(N) \le 80$ for $N \le 2 \times 10^4$; pair with `Mod. 02` residue-class buckets when $k$ must also divide $N$.

## Symptom-First Problem Signal Index
- **L689:** `"is N prime?"`, `"all divisors of N"` | Factors pair around $\sqrt{N}$. | Trial Division / $O(\sqrt{N})$ Pairs | `Mod. 03`
- **L690:** `"all primes up to N"` ($N \le 10^7$) | Mark multiples starting at $p^2$. | Sieve of Eratosthenes | `Mod. 03`
- **L691:** `"primes in [L, R]"` ($R \le 10^{12}$) | Full sieve exceeds RAM; sieve only the window. | Segmented Sieve | `Mod. 03`
- **L692:** `"factorize 10^5 numbers"` | Divide repeatedly by precomputed smallest factor. | SPF Sieve ($O(\log N)$ query) | `Mod. 03`
- **L693:** `"greatest common divisor"`, `"simultaneous cycle repeat"` | Shared factor or aligned cycle period. | `std::gcd` / `std::lcm` | `Mod. 03`
- **L694:** `"count numbers <= N coprime to N"` | Numbers sharing no prime factor with $N$. | Euler's Totient $\phi(N)$ | `Mod. 03`

## Module Registry & Complexity Reference
- **L855 (Module Registry):** `03. Number Theory` — Primes, Sieve of Eratosthenes, SPF & Segmented Sieves, divisors, GCD/LCM, $\phi(n)$.
- **L892:** Trial division primality (`03`) | $O(\sqrt{N})$ | $O(1)$ | Single primality/divisor check up to $10^{12}$.
- **L893:** Sieve of Eratosthenes (`03`) | $O(N \log\log N)$ | $O(N)$ | All primes up to $N \le 10^7$.
- **L894:** Segmented Sieve (`03`) | $O((R-L+\sqrt{R})\log\log R)$ | $O(R-L+\sqrt{R})$ | Primes in $[L, R]$ with $R \le 10^{12}$.
- **L895:** SPF Sieve Factorization (`03`) | $O(N \log\log N)$ / $O(\log N)$ | $O(N)$ | Factorizing $10^5+$ numbers up to $10^7$.

## Practice Solutions Referencing `m03`
- **L1047 (P3):** Counting primes with $R = 10^{11}, R - L = 10^6 \Rightarrow$ Segmented Sieve (`Mod. 03`).
- **L1063 (P10):** Strings/Wildcards + Divisors $\Rightarrow$ Modular Residue-Class Buckets over divisors of $N$ (`Mod. 02` + `Mod. 03`).
