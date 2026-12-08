## Reviewer Report: The Scholar (scholar-auditor) — learning_materials/02.modular_arithmetic.tex

### [BLOCKER]
None. Every worked calculation, theorem statement, diagram annotation, and exercise answer (Exercises 1–14) is arithmetically consistent, and the C++23 algorithmic logic is mathematically sound.

### [MAJOR]
- **Location:** Lines 917, 1720 | **Issue/Proposal:** The Generalized CRT runtime is stated as $O(k + \log N)$ without distinguishing $N = \prod_{i=1}^k m_i$ from the merged modulus $\operatorname{lcm}(m_1, \dots, m_k)$. For non-coprime moduli (e.g., $k$ identical moduli $m_i = M$), $\operatorname{lcm} = M$ while the algorithm takes $\Theta(k \log M) \neq O(k + \log M)$ time. | **Fix/Justification:** State the general bound as $O\bigl(k + \log(\prod_{i=1}^k m_i)\bigr)$ (noting this simplifies to $O(k + \log N)$ when moduli are pairwise coprime and is bounded by $O(k \log \max_i m_i)$ in general).
- **Location:** Lines 509, 513 | **Issue/Proposal:** The Reduce-As-You-Go subtraction rule claims $(r_1 - r_2 + m) \bmod m$ is safe in C++ because $r_1 - r_2 + m \ge 1$, omitting the upper bound $2m - 1$, which overflows signed `std::int64_t` whenever $m > \lfloor\text{INT64\_MAX}/2\rfloor$ (contradicting Line 1238's overflow warning). | **Fix/Justification:** State the precondition $2m - 1 \le \text{INT64\_MAX}$ for `(r1 - r2 + m) % m`, or note the branch-based overflow-safe form `d = r1 - r2; if (d < 0) d += m;` (matching `Modular::operator-=` on Line 1503).
- **Location:** Lines 778–783 | **Issue/Proposal:** Solving $ax \equiv b \pmod m$ with $g = \gcd(a, m) \mid b$ instructs inverting $a/g$ modulo $m/g$, which violates Section 2.3's $m \ge 2$ inverse precondition whenever $m \mid a$ (e.g., $a = 0$ or $a = m$, where $g = m$ and $m/g = 1$). | **Fix/Justification:** Explicitly note the degenerate case $m \mid a$ ($g = m$): solvable iff $m \mid b$, in which case $x_0 = 0$ and all $m$ residues $\{0, \dots, m - 1\}$ are solutions.
- **Location:** Lines 789–795 | **Issue/Proposal:** The $O(N)$ batch-inverse derivation multiplies by $(p \bmod i)^{-1}$ and notes $p \bmod i < i$, but omits why $p \bmod i \neq 0$ (if $p$ were composite with $i \mid p$, $p \bmod i = 0$ has no inverse and collapses the recurrence to $0$). | **Fix/Justification:** Explicitly state that because $p$ is prime and $2 \le i < p$, $i \nmid p$, guaranteeing $1 \le p \bmod i < i$ so $(p \bmod i)^{-1}$ exists and is already tabulated.
- **Location:** Lines 896–900 | **Issue/Proposal:** The CRT switch-formula box requires only "pairwise coprime $n_1, \dots, n_k$" while writing $(M_i^{-1} \bmod n_i)$, which is undefined under Section 2.3's $m \ge 2$ inverse convention if any $n_i = 1$. | **Fix/Justification:** Add the precondition $n_i \ge 2$ to the CRT switch formula box (noting trivial $n_i = 1$ congruences are dropped upfront, matching `solve_crt` on Line 1405).
- **Location:** Lines 1696, 1812, 1907 | **Issue/Proposal:** Line 1696 equates "last $k$ digits of $a^b$" with `mod_pow(a, b, 10^k)`, and Solution 9(1) (Line 1907) stops at $3^{10^{15}} \equiv 3^0 \equiv 1 \pmod{1000}$ without giving the 3-digit string `001`. | **Fix/Justification:** Note zero-padding to $k$ digits on Line 1696 and explicitly state the final three digits are `001` in Solution 9(1).
- **Location:** Lines 523, 1112, 1551 | **Issue/Proposal:** Three formulas omit domain preconditions: $(a \bmod (bm)) / b$ on Line 523 requires $b > 0$ (negative $b$ makes $bm < 0$); Pattern B on Line 1112 omits $K \ge 1$; Listing 4 (Line 1551) requires $k \le (\text{INT64\_MAX} - 1)/10$ so `remainder * 10 + 1` cannot overflow `int64_t`. | **Fix/Justification:** State $b > 0$ (or $|b|m$) on Line 523, $K \ge 1$ on Line 1112, and document the $k \le (\text{INT64\_MAX} - 1)/10$ overflow ceiling in Listing 4's comment.

### [EXPANSION]
- **Location:** Lines 980–983 | **Issue/Proposal:** Add a 4-line proof sketch of Generalized Euler's Theorem ($a^B \equiv a^{\phi(n) + (B \bmod \phi(n))} \pmod n$ for $B \ge \phi(n)$), which is currently asserted without justification ("Number theory guarantees..."). | **Fix/Justification:** Factor $n = \prod p_i^{e_i}$ and apply CRT: if $p_i \nmid a$, then $\phi(p_i^{e_i}) \mid \phi(n)$ gives $a^{\phi(n)} \equiv 1 \pmod{p_i^{e_i}}$; if $p_i \mid a$, then $e_i \le p_i^{e_i - 1}(p_i - 1) = \phi(p_i^{e_i}) \le \phi(n)$ forces both sides $\equiv 0 \pmod{p_i^{e_i}}$ for $B \ge \phi(n)$.
- **Location:** Lines 972–974 | **Issue/Proposal:** Introduce Multiplicative Order $\operatorname{ord}_n(a)$ and its divisibility property $\operatorname{ord}_n(a) \mid \phi(n)$ in Section 2.5 rather than leaving it solely to the Glossary (Line 1755) and Exercise 14 (Line 1840). | **Fix/Justification:** A 1-paragraph definition + 3-line division-algorithm proof closes the gap between main text and Exercise 14 and naturally introduces primitive roots ($\operatorname{ord}_p(a) = p - 1$).
- **Location:** Lines 444, 675 | **Issue/Proposal:** Briefly state that $\equiv \pmod m$ is an equivalence relation (reflexive, symmetric, transitive) and include the 1-line uniqueness proof of $a^{-1} \bmod m$ ($x \equiv x(ay) = (ax)y \equiv y \pmod m$). | **Fix/Justification:** Justifies why residue classes partition $\mathbb{Z}$ into disjoint buckets (Line 444) and backs up the uniqueness claim made in the $M = 10^9 + 7$ callout box (Line 462).
- **Location:** Lines 919–921 | **Issue/Proposal:** State the general $k$-congruence solvability criterion for non-coprime CRT alongside the 2-modulus rule. | **Fix/Justification:** Noting that $x \equiv a_i \pmod{n_i}$ ($1 \le i \le k$) has a solution iff $a_i \equiv a_j \pmod{\gcd(n_i, n_j)}$ for all pairs $i < j$ (unique modulo $\operatorname{lcm}(n_1, \dots, n_k)$) makes Section 2.4 mathematically complete.

### [MINOR]
- **Location:** Lines 538, 649, 1338, 1715 | **Issue/Proposal:** `O(log b)` is undefined at $b = 0$ and $0$ at $b = 1$, and Listing 2 (Line 1338) writes `O(log min(|a|, |b|))` instead of `O(log(min(|a|, |b|) + 2))` as on Lines 711 and 1716. | **Fix/Justification:** Sync Line 1338 to `O(log(min(|a|, |b|) + 2))` and note $b \ge 2$ (or $O(\log(b + 2))$) for binary exponentiation.
- **Location:** Line 682 | **Issue/Proposal:** The Coprime Cancellation Law proof deduces $\frac{m}{g} \mid (a - b)$ from $\frac{m}{g} \mid \frac{c}{g}(a - b)$ without citing Euclid's Lemma ($\gcd(u, v) = 1$ and $u \mid vw \implies u \mid w$). | **Fix/Justification:** Name Euclid's Lemma explicitly (cross-referencing `\modlink{m03}{Module~03}`) so the deduction is formally anchored.
- **Location:** Lines 796, 1046 | **Issue/Proposal:** Line 1046 summarizes Montgomery's Trick as $O(N)$ instead of $O(N + \log p)$ (inconsistent with Lines 801 and 1719), and Line 796 restricts it to prime $p$ though it works for any $m \ge 2$ with $\gcd(v_i, m) = 1$ via one `ext_gcd`. | **Fix/Justification:** Write `$O(N)$ / $O(N + \log p)$` on Line 1046 and add a 1-clause note on composite-$m$ generality.
- **Location:** Lines 667, 1358, 1753 | **Issue/Proposal:** The canonical range for $a^{-1} \bmod m$ ($m \ge 2$) is written as $[0, m - 1]$, though $0$ can never be an inverse for $m \ge 2$. | **Fix/Justification:** Tighten the range to $[1, m - 1]$ for precision.
- **Location:** Line 1761 | **Issue/Proposal:** Glossary defines Ring ($\mathbb{Z}/m\mathbb{Z}$) solely by closure under $+, -, \times$, omitting associativity/distributivity/unity and the prime-modulus *field* distinction. | **Fix/Justification:** Refine to "A commutative ring with unity (associative, distributive, closed under $+, -, \times$); becomes a *field* when $m$ is prime."

---

### [VERIFY-IN-PYTHON] Appendix
The Coordinator must independently verify every item below in Python during Stage 2 & Stage 4:

1. **Integer Limits & Standard Moduli (Lines 342, 463–466, 549, 1240, 1730):**
   - $2^{31}-1 = 2{,}147{,}483{,}647$; $2^{63}-1 = 9{,}223{,}372{,}036{,}854{,}775{,}807$; $2^{64}-1 = 18{,}446{,}744{,}073{,}709{,}551{,}615$; $\lfloor\sqrt{2^{63}-1}\rfloor = 3{,}037{,}000{,}499$; $\lfloor\log_2(10^{18})\rfloor = 59$.
   - $M = 10^9 + 7$ is prime, $2M < 2^{31}-1$, $M^2 < 2^{63}-1$; $998{,}244{,}353 = 119 \cdot 2^{23} + 1$ is prime.
2. **Section 1–2 Traces & Counterexamples:**
   - Negative mod: $(-17) \bmod 5 = 3$, $(-3) \bmod 12 = 9$; reduction check $(17 \times 10) \bmod 7 = 2$; division counterexample $(6/2) \bmod 4 = 3 \neq (2/2) \bmod 4 = 1$.
   - Fermat & Ext. Euclid: $2^{-1} \equiv 2^3 \equiv 3 \pmod 5$; `ext_gcd(7, 10)` iterative table rows (`(7,1,0)`, `(10,0,1)`, `(7,1,0)`, `(3,-1,1)`, `(1,3,-2)`, `(0,-10,7)`) and $7^{-1} \equiv 3 \pmod{10}$; composite counterexample $3^8 \equiv 1 \pmod{10}$ vs true $3^{-1} \equiv 7 \pmod{10}$.
   - Linear congruence & Batch inverses: $6x \equiv 9 \pmod{15} \implies x \in \{4, 9, 14\}$; `batch_inverses_1_to_n(6, 7) == [0, 1, 4, 5, 2, 3, 6]`; Montgomery on `[2, 3, 4] mod 7 == [4, 5, 2]`.
   - CRT: $(2 \bmod 3, 3 \bmod 5) \implies 8 \pmod{15}$; Fig. 3 $(2 \bmod 3, 3 \bmod 5, 2 \bmod 7) \implies 233 \equiv 23 \pmod{105}$; non-coprime $(3 \bmod 6, 7 \bmod 10) \implies 27 \pmod{30}$.
   - Euler & Generalized Euler: $\phi(10) = 4, 3^4 \equiv 1 \pmod{10}$; $\phi(12) = 4$; $2^{10} \equiv 2^{4 + (10 \bmod 4)} \equiv 4 \pmod{12}$; $2^1 \equiv 2 \neq 2^5 \equiv 8 \pmod{12}$; $2^4 \equiv 0 \neq 2^0 \equiv 1 \pmod 4$.
3. **Section 3 Pattern Mini-Checks:**
   - Wildcard period on `"A?BA?BA"`: $k = 3$ valid, $k = 4$ invalid.
   - Subarray sums divisible by $5$ on `[4, -9, 2, 5, -3]`: prefix sums `[0, 4, -5, -3, 2, -1]`, mods `[0, 4, 0, 2, 2, 4]`, count $= 3$.
   - Cycle skipping on $f(x) = (x^2 + 3) \bmod 11, x_0 = 0$: $\mu = 2, \lambda = 3, x_{10^9} = 8$.
4. **Section 4 Worked Examples (Examples 4.1–4.5):**
   - Ex 4.1: `"A?B?A?B?"` smallest valid period $k = 4$, $k = 6$ invalid.
   - Ex 4.2: $2^{19} \bmod 13 = 11$ (and all 5 bit-trace states).
   - Ex 4.3: $17^{-1} \bmod 43 = 38$; `ext_gcd(17, 43) == (1, -5, 2)` in 5 loop iterations.
   - Ex 4.4: 3-clock CRT $= 23 \pmod{105}$; adding $x \equiv 5 \pmod 6 \implies 23 \pmod{210}$.
   - Ex 4.5: Smallest repunit divisible by $7$ has length $6$ ($111{,}111 = 7 \times 15{,}873$; Horner trace $1, 4, 6, 5, 2, 0$).
5. **All 14 Exercises (`ex1`–`ex14`, Lines 1857–1940):**
   - **Ex 1:** C++ truncated vs math mod for `(-1, 7) -> -1/6`, `(-14, 7) -> 0/0`, `(-17, 5) -> -2/3`, `(-7, 11) -> -7/4`.
   - **Ex 2:** $(10^{18} / 2) \bmod (10^9 + 7) = 500{,}000{,}028$; $2^{-1} \bmod (10^9 + 7) = 500{,}000{,}004$.
   - **Ex 3:** $3^{11} \bmod 7 = 5$ (bit-by-bit trace).
   - **Ex 4:** $9^{-1} \bmod 23 = 18$; $9^{21} \bmod 23 = 18$ (repeated-squaring trace $9^2 \equiv 12, 9^4 \equiv 6, 9^8 \equiv 13, 9^{16} \equiv 8$).
   - **Ex 5:** $x \equiv 3 \pmod 5, x \equiv 4 \pmod 7 \implies x = 18 \pmod{35}$.
   - **Ex 6:** $2^{100} \bmod 12 = 4$ (and powers $2^1..2^5 \bmod 12 = 2, 4, 8, 4, 8$).
   - **Ex 7:** $7^{2026} \bmod 100 = 49$; $\phi(100) = 40$; $7^4 \equiv 1 \pmod{100}$.
   - **Ex 8:** $(4 \times 10^9)^2 > 2^{63} - 1$; `mod_pow(-3, 1, 10^9+7) = 10^9 + 4`; `mod_pow(a, 0, 1) = 0`.
   - **Ex 9:** $3^{10^{15}} \bmod 1000 = 1$ (`001`); $\phi(1000) = 400 \mid 10^{15}$; $10! < 10^9+7$; CRT $(1 \bmod 4, 2 \bmod 9, 3 \bmod 5) \implies 173 \pmod{180}$.
   - **Ex 10:** $7^{-1} \bmod 26 = 15$ (`ext_gcd(7, 26)` gives $3(26) - 11(7) = 1$).
   - **Ex 11:** $5^{12} \bmod 14 = 1$, $\phi(14) = 6$, $5^{-1} \equiv 5^5 \equiv 3 \pmod{14}$.
   - **Ex 12:** `[3, -5, 2, 6, -2], K = 4` $\implies$ 4 valid subarrays (`[3,-5,2]`, `[3,-5,2,6,-2]`, `[2,6]`, `[6,-2]`).
   - **Ex 13:** $0^0 \bmod 7 = 1$; $5^{100} \bmod 1 = 0$; $6x \equiv 3 \pmod 9 \implies \{2, 5, 8\}$; $2^1 \bmod 12 = 2 \neq 2^5 \bmod 12 = 8$; $2^6 \bmod 12 = 4$.
   - **Ex 14:** $2^k \bmod 7$ for $k=1..6$ is $2, 4, 1, 2, 4, 1$; $\operatorname{ord}_7(2) = 3$; $2^{1000} \bmod 7 = 2$.
6. **Algorithmic Edge-Case Fuzzing (Listings 1–5):**
   - Fuzz `mul_mod` (binary-addition fallback), `mod_pow`, `ext_gcd`, `mod_inverse`, `solve_crt` (coprime, non-coprime solvable, non-coprime inconsistent, `mod == 1`, negative remainders, `lcm` near `INT64_MAX`), `batch_inverses_1_to_n`, `batch_inverses_arbitrary`, and `smallest_repunit_divisible_by` against Python big-int ground truth.
