# Stage 3B Writer Handoff — `m03` (`learning_materials/03.number_theory.tex`)

**Status:** Complete  
**Automated Check:** `python3 learning_materials/verify_learning_materials.py learning_materials/03.number_theory.tex --strict-dir --cpp` -> **[PASS]** (`cpp_checked=9`, 0 errors, 0 warnings)

---

## 1. Clean-Slate Rewrites Executed (Charter Rule 5)

All 6 targeted sections/subsections were scrapped and rewritten from a clean whiteboard, and all remaining subsections (`overviewbox`, Divisor Symmetry, $\tau/\sigma$, GCD/coprimality, Euclidean Algorithm, LCM, $\phi(n)$ intuition, Eratosthenes Sieve, Segmented Sieve) were elevated to break the formulaic beat cadence and eliminate box stacking:

1. **Section 1 (Foundations: Divisibility, Primes, and Integers):** Packing/crates visual for divisibility, rectangle-tiling visual for prime "atoms", and Euclid's 5-line proof of infinitely many primes.
2. **Section 2.2 (Fundamental Theorem of Arithmetic & Trial-Division Factorization):** Prime-bin vector mental model, empty-product convention ($n = 1$), union-of-primes indexing, Euclid's Lemma, and full whiteboard trace of $O(\sqrt{n})$ trial-division factorization on $n = 156$.
3. **Section 2.4 (Perfect Numbers):** 2,300-year Euclid--Euler story, 2-line $\sigma$-product proof for $2^{p-1}(2^p - 1)$, and the open mystery of odd perfect numbers.
4. **Section 2.8 (Euler's Totient Function & Identities):** Clock-jump / reduced-fraction hook, explicit "why don't exponents change the survivor fraction?" pause ($n = 6$ vs. $n = 12$), and whiteboard derivations of $\phi(p^k)$, coprime multiplicativity, and Gauss's $\sum_{d \mid n} \phi(d) = n$ via fraction reduction on $n = 6$.
5. **Section 3.2 (SPF Sieve — "The Breadcrumb Trail"):** Step-by-step build trace on $N = 12$ (`std::iota`, `if (spf[j] == j)` guard, primes $> \sqrt{N}$), query trace on $x = 60$ with `Figure~\ref{fig:m03_spf_chain}`, and iterative divisor expansion (`SpfFactorizer::divisors`).
6. **Section 4 (Worked Examples):** Replaced all sterile plug-in drills with 7 high-value, mostly disguised cold-problem walkthroughs narrating the solver's inner monologue (Examples 4.1--4.7).

---

## 2. Worklist Traceability (`[B1]`--`[B6]`, `[M1]`--`[M23]`, `[E1]`--`[E9]`)

### Blockers
- **`[B1]`:** Embedded verified `segmented_sieve` from `stage3/sec5_code.tex` (Listing 5.7) with `std::int64_t limit`, `if (rem != 0 && p - rem > R - L) continue;`, and `if (m > R - p) break;`, plus matching watchout note in Section 3.3.
- **`[B2]`:** Added dedicated Section 3.5 (*Pattern 5: The Batch Totient Sieve*) with explicit hand trace on $N = 6$, explaining `phi[p] == p`, outer loop to $N$, intentional `m = p` contrasting Eratosthenes' Ex 6 bug, and $O(N \log\log N)$ complexity.
- **`[B3]`:** Fixed Section 1.2 to state "every even integer *greater than $2$* is divisible by $2$ and therefore composite."
- **`[B4]`:** Qualified Euler's Theorem in Section 2.8: "$a^{\phi(n)} \equiv 1 \pmod n$ whenever $\gcd(a, n) = 1$ (for $n \ge 1$)."
- **`[B5]`:** Restricted prime-reciprocal sum in Section 3.1 callout to $p \le \sqrt{N}$: $\sum_{p \le \sqrt{N}} \frac{1}{p} = \ln\ln\sqrt{N} + M + O(1/\ln N) = \ln\ln N + O(1)$.
- **`[B6]`:** Fixed SPF hop bound in Section 3.2 and `fig:m03_spf_chain` to $\lfloor \log_2(10^7) \rfloor = 23$ ($2^{23} = 8{,}388{,}608 \le 10^7 < 16{,}777{,}216 = 2^{24}$).

### Majors
- **`[M1]`:** Consolidated into canonical **Front Matter + Sections 1--9 + 3 Back-Matter Sections** (old Sections 2, 3, 4 merged as subsections of Section 2).
- **`[M2]`:** Updated preamble to `headheight=22pt`, `\renewcommand{\arraystretch}{1.32}`, and moved `\usepackage{hyperref}` after `\usetikzlibrary{...}`.
- **`[M3]`:** Executed all 6 clean-slate rewrites, varied hooks (36-tile puzzle first, clock jumps, $252 \times 105$ room tiling first, lighthouse beacons, Eratosthenes wax tablet, sliding spotlight), moved Before/After table to Section 3.7 recap, and broke mechanical beat-template repetition.
- **`[M4]`:** Added 6-row remainder-mod-6 table in Section 2.1 deriving $6k \pm 1$ for $n \ge 5$, and repurposed Exercise 14 (`Derive`) to test smallest composites $25 = 6(4)+1$ and $35 = 6(6)-1$ plus why `n % 2 == 0 || n % 3 == 0` is mandatory.
- **`[M5]`:** Defined natural logarithm $\ln N$ (base $e \approx 2.718$) in `prereqbox` and reconciled $\log_2(\log_2 10^9) \approx 5$ with $\ln(\ln 10^9) \approx 3.03$.
- **`[M6]`:** Explicitly defined *multiplicative function* in Section 2.3 with concrete check $\tau(12) = \tau(4)\tau(3) = 6$, and proved $\phi$ multiplicativity in Section 2.8.
- **`[M7]`:** Glossed `multiset`, `residue classes`, `lattice grid`, `TLE`, `MLE`, `SPF`, `Miller--Rabin`, `Pollard's Rho`, and forward-referenced $\gcd$/$\operatorname{lcm}$ in Section 2.2.
- **`[M8]`:** Added 1-step auto-swap ($\gcd(105, 252) \to \gcd(252, 105)$) and explicit 2-step halving chain $(a, b) \to (b, r) \to (r, b \bmod r)$ in Section 2.6.
- **`[M9]`:** Added "not both zero" / $\gcd(0,0)=0$ and "$a,b\neq 0$" / $\operatorname{lcm}(a,0)=\operatorname{lcm}(0,b)=0$ conventions across Section 2 prose, Notation Box, and Section 8 Glossary.
- **`[M10]`:** Stated $n = 1$ empty-product convention ($k = 0 \implies \prod = 1$) and union-of-primes indexing ($a_p, b_p \ge 0$) in Section 2.2.
- **`[M11]`:** Embedded two-vector sorted `get_divisors` (Listing 5.2) and explained the trick in Section 2.1 + Example 4.1, plus noted $\tau(n) = o(n^\varepsilon)$ in Section 2.3.
- **`[M12]`:** Derived Segmented Sieve complexity $O((R-L+1)\log\log R + \sqrt{R}\log\log R)$ in Section 3.3 prose.
- **`[M13]`:** Clarified $N = 10^7$ counts in Section 3.1: loose no-early-exit $O(N\sqrt{N}) \approx 2 \times 10^{10}$, early-exit $\Theta(N^{3/2}/\ln N) \approx 1.3 \times 10^9$ ($\approx 4.3 \times 10^8$ with $6k\pm 1$), exact Eratosthenes marks $= 2.29 \times 10^7$.
- **`[M14]`:** Embedded updated `fig:m03_divisor_symmetry` verbatim from `stage3/diagrams.tex`.
- **`[M15]`:** Added *Practical Bounds for Cold Problem Solving* callout ($\tau(n) \le 128, 240, 1{,}344, 6{,}720$; $\omega(n) \le 9, 15$; $\tau(n) \le 2\sqrt{n}$) and *Divisors Are Not Monotonic* `watchoutbox` in Section 2.3.
- **`[M16]`:** Added Section 3.4 (*Harmonic Divisor Sieve*), Example 4.6, and Listing 5.8 (`divisor_tables`, `max_gcd_pair`, `count_exact_gcd_pairs`).
- **`[M17]`:** Added Multi-Element GCD & Capped Iterated LCM patterns (prefix/suffix GCD with identity `0`, $O(\log A_{\max})$ distinct prefix GCDs, difference invariance, and `capped_lcm`) in Section 2.7, Example 4.3, and Listing 5.4.
- **`[M18]`:** Explained `SpfFactorizer::divisors` and $O(1)$ `is_prime` in Section 3.2, traced in Example 4.7 and Exercise 12, and embedded verbatim in Listing 5.6.
- **`[M19]`:** Upgraded Ex 3 (100-lockers hook), Ex 9 (disguised parts 2--3 + explicit $k, M$ in Sol 9(1)), Ex 11 (non-spoiled buggy snippet without `#include`), Ex 12 (SPF divisor expansion + `capped_lcm` trace), Ex 14 ($6k\pm 1$ composites $25, 35$), and Ex 4.5 (Segmented Sieve on $[30, 50]$ triggering $p^2 = 49 > 35$). Included minor polish notes on $\sigma(n)$ overflow, divide-first LCM overflow when true LCM $> 2^{64}-1$, PIE $P_S \mid n$ exact division, and general divisibility $0 \mid 5$.
- **`[M20]`:** Added `\Needspace*{12\baselineskip}` before *Quick Reference: Keyword-to-Tool Mapping*, explicitly referenced all 5 figures in prose (`Figure~\ref{fig:m03_...}`), and placed narrative bridges between adjacent boxes.
- **`[M21]`:** All 5 figure labels use `fig:m03_` prefix (`fig:m03_divisor_symmetry`, `fig:m03_euclid_tiling`, `fig:m03_sieve_matrix`, `fig:m03_spf_chain`, `fig:m03_segmented_sieve`).
- **`[M22]`:** Expanded `\idxterm{...}` to 18 clean Title Case, max 2-level, `makeindex`-safe entries (fixed `Sieve!Eratosthenes`, split `Euclidean Algorithm`).
- **`[M23]`:** Completed Section 8 Glossary (Core Concepts + Mathematical Symbols), removed the exact verbatim duplicate `2026-11-29` Version History row, and appended a concise print-native `2026-12-11` row.

### Expansions
- **`[E1]`:** Euclid's 5-line proof of infinitely many primes ($P = p_1\cdots p_k + 1$) in Section 1.2.
- **`[E2]`:** Section 2.5 (*Legendre's Formula*), Example 4.2 ($130!$), and `legendre_vp` in Listing 5.3.
- **`[E3]`:** Euclid's Lemma in Section 2.2 and Linear Diophantine Equations ($ax + by = c$) + Extended Euclid recap with `\modlink{m02}{Module~02}` in Section 2.6.
- **`[E4]`:** Euclidean Fibonacci worst-case aside in Section 2.6.
- **`[E5]`:** Euler's $O(N)$ Linear Sieve + odd-only/bit-packed note in Section 3.1, and `linear_sieve` in Listing 5.5.
- **`[E6]`:** Section 3.6 (*Deterministic 64-Bit Miller--Rabin Primality*) with Carmichael $n = 561$ witness trace and `is_prime_u64` in Listing 5.1.
- **`[E7]`:** Explained `abs_u64` and `isqrt`'s `while` adjustment loops in Section 5 prose, and added *How to Spot Disguised Number Theory* monologue to Section 6.
- **`[E8]`:** Embedded `fig:m03_spf_chain` and `fig:m03_segmented_sieve` verbatim from `stage3/diagrams.tex`.
- **`[E9]`:** Emitted exact Sync Queue bullets in Section 4 below.

---

## 3. Newly Added Numerical Calculations & Traces for Stage-4 Python Auditing

Please independently verify every calculation below via a Python script in Stage 4:

1. **Sec 1.2 (Euclid's Infinitude of Primes):** $2\cdot 3\cdot 5 + 1 = 31$ (prime); $2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 13 + 1 = 30{,}031 = 59 \times 509$ (both prime).
2. **Sec 2.2 (Trial Division Trace):** $156 = 2^2 \cdot 3^1 \cdot 13^1$ ($156 \to 78 \to 39 \to 13$).
3. **Sec 2.3 (Practical Bounds):** $\max_{n \le 10^5} \tau(n) = 128$, $\le 10^6 \to 240$, $\le 10^9 \to 1{,}344$, $\le 10^{12} \to 6{,}720$; product of first 10 primes $> 6.4 \times 10^9$ ($\omega(n) \le 9$ for $n \le 10^9$), product of first 16 primes $> 10^{18}$ ($\omega(n) \le 15$ for $n \le 10^{18}$).
4. **Sec 2.5 (Legendre's Formula):** $v_5(100!) = 20 + 4 = 24$; $v_2(100!) = 50 + 25 + 12 + 6 + 3 + 1 = 97$.
5. **Sec 2.6 (Linear Diophantine):** $6x + 9y = 15$: $g = 3$, $6(-1) + 9(1) = 3$, $(x^*, y^*) = (-5, 5)$, $k = 2 \implies (1, 1)$ gives $6(1) + 9(1) = 15$.
6. **Sec 2.7 (Difference Invariance):** $[10, 16, 28] \implies D = \gcd(6, 18) = 6$; $x = 2 \implies \gcd(12, 18, 30) = 6 = \gcd(12, 6)$; $x = 1 \implies \gcd(11, 17, 29) = 1 = \gcd(11, 6)$.
7. **Sec 3.2 (SPF Build on $N = 12$ & Hop Bound):** `spf[0..12] = [0, 1, 2, 3, 2, 5, 2, 7, 2, 3, 2, 11, 2]`; $2^{23} = 8{,}388{,}608 \le 10^7 < 16{,}777{,}216 = 2^{24}$.
8. **Sec 3.4 (Harmonic Exact-GCD Trace on `[2, 4, 6, 8]`):** `exact[4] = 1`, `exact[2] = 5`, all other `exact[g] = 0`; sum $= 6 = \binom{4}{2}$.
9. **Sec 3.5 (Batch Totient Sieve on $N = 6$):** $\phi(1..6) = [1, 1, 2, 2, 4, 2]$.
10. **Sec 3.6 (Miller--Rabin on $n = 561 = 3 \cdot 11 \cdot 17$):** $560 = 2^4 \cdot 35$; $a = 2 \implies 2^{35} \equiv 263 \to 166 \to 67 \to 1 \pmod{561}$.
11. **Ex 4.1 ($n = 180$):** $180 = 2^2 \cdot 3^2 \cdot 5^1$, $\tau(180) = 18$, $\sigma(180) = 546$, `small = [1,2,3,4,5,6,9,10,12]`, `large = [180,90,60,45,36,30,20,18,15]`.
12. **Ex 4.2 ($130!$):** $v_5(130!) = 26 + 5 + 1 = 32$; $v_2(130!) = 65 + 32 + 16 + 8 + 4 + 2 + 1 = 128$.
13. **Ex 4.3 (Shift GCD & Capped LCM):** `[14, 26, 44]`: $D = \gcd(12, 30) = 6$; $x = 2 \to 2$; $x = 4 \to 6$. `capped_lcm([12, 18, 25], 1000) = 900`.
14. **Ex 4.5 (Segmented Sieve $[30, 50]$):** base primes $\{2, 3, 5, 7\}$, survivors $\{31, 37, 41, 43, 47\}$.
15. **Ex 4.6 (Exact-GCD Pairs `[6, 10, 12, 15, 18]`):** `exact[6] = 3`, `exact[5] = 1`, `exact[3] = 3`, `exact[2] = 3`, `exact[1] = 0`; sum $= 10 = \binom{5}{2}$.
16. **Ex 4.7 (SPF + Divisors on $x = 84$):** $84 = 2^2 \cdot 3^1 \cdot 7^1$, $\tau(84) = 12$, expanded list `{1, 2, 4, 3, 6, 12, 7, 14, 28, 21, 42, 84}`.
17. **Ex 12 (Practice Sheet):** `divisors(60)` produces all 12 divisors `{1, 2, 4, 3, 6, 12, 5, 10, 20, 15, 30, 60}`; `capped_lcm([12, 15, 14], 100)` returns `std::nullopt` (true LCM $= 420 > 100$).
18. **Ex 14 (Practice Sheet):** Smallest composites $\ge 5$ of forms $6k+1$ and $6k-1$ are $25 = 5^2$ and $35 = 5 \times 7$.

---

## 4. Pending `00.problem_solving_guide` Sync Queue Items (`[E9]`)

Append the following bullets to the Pending `00.problem_solving_guide` Sync Queue (for Phase E5.2):

- **Module 03 — Harmonic Divisor Sieve (`O(M log M)`):** Add Symptom-First Signal Index row for *"Max GCD pair, exact-GCD pair count, or batch divisor tables over array values $\le 10^6$"* $\to$ Harmonic Divisor Sieve (`\modlink{m03}{Module~03}`).
- **Module 03 — Difference-Invariant & Prefix/Suffix GCD:** Add Symptom-First Signal Index row for *"GCD of an array after adding uniform shift $x$ across many queries, or GCD after deleting one element"* $\to$ Difference-Invariant GCD ($\gcd(a_1 + x, D)$) / Prefix-Suffix GCD (`\modlink{m03}{Module~03}`).
- **Module 03 — Legendre's Formula ($v_p(n!)$):** Add Symptom-First Signal Index row for *"Trailing zeros of $n!$ or highest power of prime $p$ dividing $n!$ or $\binom{n}{k}$"* $\to$ Legendre's Formula in $O(\log_p n)$ (`\modlink{m03}{Module~03}`).
- **Module 03 — Deterministic 64-Bit Miller--Rabin:** Update primality constraint row in `00.problem_solving_guide.tex` to route $10^{14} < N < 2^{64}$ single primality tests to 12-base Deterministic Miller--Rabin (`\modlink{m03}{Module~03}`).
