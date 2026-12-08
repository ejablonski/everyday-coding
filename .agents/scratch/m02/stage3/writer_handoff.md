# Stage 3B Writer Handoff — `m02` (`learning_materials/02.modular_arithmetic.tex`)

## 1. Revision Brief Mapping (`[M1]`–`[M17]`, `[E1]`–`[E2]`)

- **[M1] `solve_linear_congruence(a, b, m)` in Listing 2:** Embedded verbatim from `stage3/sec5_code.tex` into Section 5.2, with matching Section 2.4 prose (including the degenerate `m | a` case returning `{0, 1}` when `m | b`, `std::nullopt` otherwise).
- **[M2] Prose-to-Code Parity & Comments in Listings 2, 4, 5:** Embedded verbatim from `stage3/sec5_code.tex`. Section 2.7 bridges directly to `solve_crt`'s `cur_m % mod` / `cur_r % mod` reduction; Section 2.3/5.2 sync `O(log(min(|a|, |b|) + 2))` and `[1, m - 1]`; Section 5.4 documents both `k <= (INT64_MAX - 1) / 10` and `k <= 10^7`; Section 2.5 matches Listing 5's `((up - q) * prev) % up`.
- **[M3] Listing 5 Hygiene & Edge-Case Hardening:** Embedded verbatim (`#include <cstddef>`, cached normalized `v` in `res[i]`, `-1` sentinel with `unsigned char` in `has_wildcard_period`) and documented in Section 5.5 intro.
- **[M4] Live Compile & Unit-Test Gate:** Completed by Stage 3A `cpp-engineer`; all 5 listings embedded verbatim with zero alterations.
- **[E1] New TikZ Lollipop Diagram (`fig:m02_cycle_lollipop`):** Embedded verbatim from `stage3/diagrams.tex` into Section 3.3 and cross-referenced from Section 2.8.
- **[E2] New TikZ Montgomery Peel-Off Diagram (`fig:m02_montgomery_peel`):** Embedded verbatim from `stage3/diagrams.tex` into Section 2.5, with matching prose trace on `[2, 3, 5, 2] mod 7`.
- **[M5] Curated Openers & No Cold `notationbox` Walls:** Upgraded Overview box to end with a curiosity hook; opened Sec 1.1 ("Today is Tuesday—what day is 10,000 days from now?"), Sec 1.2 (`25!` / `21!` `int64_t` overflow disaster), Sec 2.2 ($3^{16}$ squaring $\to$ gluing powers of 2 for $13$), Sec 2.3 (scrambled 7-hour clock cipher + sticky-note invention of forward `ext_gcd`), Sec 2.6 (3rd-century *Sunzi Suanjing* soldiers riddle), and Sec 2.8 ("last digit of $7^{7^7}$?") before any `notationbox`; removed all mechanical `\painbeat`/`\ahabeat`/`\examplebeat` labels from prose.
- **[M6] Clean-Slate Sec 2.1 (Bucket Splitting & Safe Subtraction):** Rewrote as a whiteboard mystery; added side-by-side Bucket Splitting trace (`[2] mod 4` halving vs. `[3] mod 7` via $2^{-1} = 4$); added $2m - 1 \le \texttt{INT64\_MAX}$ precondition + branch-safe subtraction alternative; derived $(a \bmod (bm)) / b$ with $b > 0, b \mid a$ and $(14/2) \bmod 4 = 3$ check; fixed Ex 2 hint without over-scaffolding.
- **[M7] Clean-Slate Sec 2.4 & 2.5:** Dedicated Sec 2.4 for Linear Congruences (frog-on-ring mental model, degenerate $m \mid a$ case) + `calloutbox` for Modular Fractions (`P * Q^(-1) mod p`) & $p$-adic Valuation `(non_p_prod, zero_count)`. Dedicated Sec 2.5 for $O(N)$ batch inverses $1 \dots N \bmod p$ (proving $1 \le p \bmod i < i$ via primality of $p$) and Montgomery's Trick (combined-crate analogy, `fig:m02_montgomery_peel`, $O(N + \log p)$, composite-$m$ generality note).
- **[M8] Clean-Slate Sec 2.7 (Generalized Non-Coprime Pairwise CRT):** Dedicated subsection opening with impossible 4-hour odd bus vs. 6-hour even train schedule, $x = r_1 + m_1 t$ derivation + 1-line $\operatorname{lcm}(m_1, m_2)$ proof, bridge to `solve_crt`, $n_i \ge 2$ precondition on Sec 2.6 coprime CRT box, $k$-congruence pairwise solvability criterion, and corrected $O(k + \log \prod_{i=1}^k m_i)$ runtime bound (noting $\Theta(k \log M)$ for $k$ identical moduli).
- **[M9] Deepen Sec 2.8 (Multiplicative Order & Generalized Euler):** Added Multiplicative Order $\operatorname{ord}_n(a)$ with $7^4 \equiv 1 \pmod{100}$ example and 3-line division-algorithm proof of $\operatorname{ord}_n(a) \mid \phi(n)$; moved `\idxterm{Multiplicative Order}` here from Glossary; expanded Generalized Euler with "poisoned shared factor" lollipop, 1-line $B = (\phi(n) + r) + (q - 1)\phi(n)$ algebra, 4-line prime-power + CRT proof sketch, saturating-threshold pattern `x < m ? x : m + (x % m)`, and Watch Out bullet guarding `a % p == 0` under Fermat exponent reduction.
- **[M10] Clean-Slate Sec 2.9 (Real-World Systems):** Replaced bullet dump with ISBN-10 detective trace (`0-306-40615-2`, swapping `5` and `2`, why prime $11$ catches single typos & adjacent swaps) and tiny-prime RSA trace ($p = 3, q = 11, n = 33, \phi(33) = 20, e = 3, d = 7, M = 4 \to C = 31 \to M = 4$); removed `\renewcommand{\arraystretch}{1.15}` from Checksum table.
- **[M11] Clean-Slate Sec 3 (4 Dedicated Disguised-Pattern Subsections):** Removed redundant recap table; split into Sec 3.1 (Wildcard Bucketing, anchored `fig:m02_residue_buckets`), Sec 3.2 (Prefix-Sum Mod-$K$ with $K \ge 1$ precondition + longest-subarray `first_idx[r]` generalization), Sec 3.3 (Cycle Period Skipping with `notationbox` + `fig:m02_cycle_lollipop`), and Sec 3.4 (Horner decimal streaming with 50,000-digit hook, mod-3/mod-9 digit-sum wink, `a % p == 0` reminder, and explicit $k$ repunits into $k - 1$ nonzero buckets Pigeonhole clause).
- **[M12] Clean-Slate Sec 4 (Story-Driven Worked Examples):** Replaced duplicate Examples 4.1 and 4.4 with fresh cold-problem walkthroughs: Ex 4.1 (non-coprime power tower $2^{3^{100}} \bmod 12 = 8$) and Ex 4.4 (non-coprime CRT server maintenance windows $x \equiv 5 \pmod 6,\; 7 \pmod{10},\; 5 \pmod 9 \implies 77 \pmod{90}$), and upgraded Ex 4.2, 4.3, 4.5 with blank-page inner monologue.
- **[M13] Sec 5 Intros & Sec 6 De-Duplication:** Added Russian peasant intuition in Sec 5.1, `Modular<Mod>` DP motivation + runtime-modulus note in Sec 5.3, de-duplicated Sec 6 with "How to Spot Disguised Remainders" coaching block, standardized circular-array formula to `safe_mod(idx + safe_mod(step, N), N)`, and noted zero-padding for "last $k$ digits".
- **[M14] Upgrade Exercises & Fix Solution Defects:** Replaced Ex 7 with Cycle Period Skipping on $x_{t+1} = (2x_t + 1) \bmod 14$ ($x_{1002} = 7$); replaced Ex 10 with Non-Coprime CRT Cargo Drones ($x \equiv 4 \pmod 6,\; 2 \pmod 8 \implies x = 10$, period $24$) with matching trap note; added 4th disguised wildcard-period scenario to Ex 9 (`Triage`) and `001` zero-padding note in Solution 9(1); wrapped Ex 3 and Ex 5 in 1-sentence puzzle hooks.
- **[M15] Typography & Page-Flow Fixes:** Removed `\begingroup\small\setlength{\parskip}{1pt}` / `\endgroup` from Practice Sheet; restored canonical Page 1 Title Banner (`top=12pt, bottom=12pt, after skip=10pt`) and TOC (`\vspace{2pt}`, `\parskip=1pt`, `\small`); added `\Needspace*{10--12\baselineskip}` guards before boxes/tables; kept prose in crisp 4–5 line paragraphs.
- **[M16] Mathematical Precision & Terminology Polish:** Stated $\equiv \pmod m$ is an equivalence relation; added 1-line uniqueness proof of $a^{-1} \bmod m$; named Euclid's Lemma (`\modlink{m03}{Module~03}`) in Coprime Cancellation; tightened canonical inverse range to $[1, m - 1]$; updated Binary Exp bound to $O(\log(b + 2))$; clarified set-builder `|` vs. divides `|`; spelled out "if and only if" (0 `iff` in prose).
- **[M17] Glossary, `\idxterm` & Version History:** Added $\operatorname{rem}(a, m)$, $\mu/\lambda$, $d(N)$, Coprime Cancellation Law, Cycle Period Skipping, Horner Reduction; refined Ring ($\mathbb{Z}/m\mathbb{Z}$) to note commutative ring with unity / field when $m$ is prime; verified 20 Title Case singular `makeindex`-safe `\idxterm` entries (with `\idxterm{Multiplicative Order}` moved to Sec 2.8); appended `2026-12-08` Version History row (leaving all 8 prior rows untouched).

---

## 2. Sections Clean-Slate Rewritten

- **Front Matter:** Title Banner padding, `overviewbox`, TOC spacing.
- **Section 1:** Sections 1.1 and 1.2 (preserving `fig:m02_mod_clock`).
- **Section 2:** All 9 subsections 2.1–2.9 (preserving `fig:m02_bin_exp` and `fig:m02_crt_clocks`, embedding `fig:m02_montgomery_peel`).
- **Section 3:** All 4 subsections 3.1–3.4 + Exercise 7 (preserving `fig:m02_residue_buckets`, embedding `fig:m02_cycle_lollipop`).
- **Section 4:** All 5 worked examples (4.1–4.5).
- **Section 5:** All 5 subsection intros + all 5 Stage 3A `lstlisting` blocks verbatim.
- **Section 6–8 & Back Matter:** Sec 6 de-duplication, Sec 7 bounds, Sec 8 Glossary expansion, Practice Sheet typography & Ex 9–10, Solutions 7/9/10, and `2026-12-08` Version History row.

---

## 3. Newly Added / Modified Calculations & Exercises for Stage-4 Python Audit

Please verify every item below in Stage 4's Python math audit script:
1. **Sec 1.1 hook:** $10{,}000 = 1{,}428 \times 7 + 4$ (Tuesday $+ 4 =$ Saturday).
2. **Sec 1.2 hook:** $20! = 2{,}432{,}902{,}008{,}176{,}640{,}000 < 2^{63} - 1 < 21!$.
3. **Sec 2.1 Bucket Splitting & Division Formula:**
   - Halving $\{2, 6, 10, 14\} \to \{1, 3, 5, 7\} \equiv \{1, 3, 1, 3\} \pmod 4$.
   - Multiplying $\{3, 10, 17, 24\}$ by $4 \pmod 7 \to \{12, 40, 68, 96\} \equiv \{5, 5, 5, 5\} \pmod 7$ ($2 \cdot 4 \equiv 1 \pmod 7$).
   - $(14 / 2) \bmod 4 = (14 \bmod 8) / 2 = 3$.
4. **Sec 2.4 Linear Congruence & $p$-adic Valuation:**
   - Frog on $m = 15, a = 6$: $0 \to 6 \to 12 \to 3 \to 9 \to 0$.
   - $6x \equiv 9 \pmod{15} \implies x \in \{4, 9, 14\} \pmod{15}$.
   - $p$-adic valuation mod $7$: $(1, 0) \times 3 \to (3, 0) \times (7^1 \cdot 2) \to (6, 1) \div (7^1 \cdot 1) \to (6, 0)$, value $6 = (3 \cdot 14 / 7) \bmod 7$.
5. **Sec 2.5 Montgomery's Trick (`fig:m02_montgomery_peel`):**
   - $a = [2, 3, 5, 2] \pmod 7 \implies P = [2, 6, 2, 4]$, $P_3^{-1} = 4^{-1} \equiv 2$, backward $P_i^{-1} = [4, 6, 4, 2]$, outputs $a_i^{-1} = [4, 5, 3, 4]$.
6. **Sec 2.8 Euler Riddle & Multiplicative Order:**
   - $7^{7^7} \bmod 10$: $\phi(10) = 4$, $7^7 \equiv (-1)^7 \equiv 3 \pmod 4$, $7^3 = 343 \equiv 3 \pmod{10}$.
   - $\operatorname{ord}_{100}(7) = 4$: $7^1=7, 7^2=49, 7^3=343\equiv 43, 7^4=2401\equiv 1 \pmod{100}$, and $4 \mid \phi(100) = 40$.
7. **Sec 2.9 ISBN-10 & Tiny-Prime RSA:**
   - ISBN-10 `0-306-40615-2`: $\sum (11 - i) x_i = 132 = 12 \times 11 \equiv 0 \pmod{11}$; swapping last two digits shifts sum by $-3 \not\equiv 0 \pmod{11}$.
   - RSA $p = 3, q = 11 \implies n = 33, \phi(33) = 20, e = 3, d = 7$; $M = 4 \implies C = 4^3 \bmod 33 = 31 \implies 31^7 \bmod 33 = 4$.
8. **Sec 3.2 Longest Subarray Mod $K$:**
   - `arr = [4, -9, 2, 5, -3]`, $K = 5$: $P = [0, 4, -5, -3, 2, -1]$, rem mod $5 = [0, 4, 0, 2, 2, 4]$, longest subarray `[-9, 2, 5, -3]` has length $5 - 1 = 4$ and sum $-5$.
9. **Sec 3.3 Lollipop (`fig:m02_cycle_lollipop`):**
   - $f(x) = (x^2 + 3) \bmod 11, x_0 = 0$: $0 \to 3 \to 1 \to 4 \to 8 \to 1$ ($\mu = 2, \lambda = 3$), $x_{100} = x_4 = 8$.
10. **Exercise 7 (New — Cycle Period Skipping):**
    - $x_{t+1} = (2x_t + 1) \bmod 14, x_0 = 0$: $0 \to 1 \to 3 \to 7 \to 1$ ($\mu = 1, \lambda = 3$); $x_{1002} = x_{1 + ((1002 - 1) \bmod 3)} = x_3 = 7$.
11. **Example 4.1 (New — Non-Coprime Power Tower):**
    - $2^{3^{100}} \bmod 12$: $\phi(12) = 4$, $3^{100} \equiv 1 \pmod 4$, $2^{4 + 1} = 32 \equiv 8 \pmod{12}$.
12. **Example 4.4 (New — Non-Coprime Pairwise CRT):**
    - $x \equiv 5 \pmod 6,\; x \equiv 7 \pmod{10} \implies x \equiv 17 \pmod{30}$; merge with $x \equiv 5 \pmod 9 \implies x \equiv 77 \pmod{90}$; adding $x \equiv 4 \pmod 9$ is inconsistent ($77 \equiv 2 \not\equiv 1 \equiv 4 \pmod 3$).
13. **Exercise 10 (New — Non-Coprime Cargo Drones):**
    - $x \equiv 4 \pmod 6,\; x \equiv 2 \pmod 8 \implies x \equiv 10 \pmod{24}$.
14. **Exercise 9(1) (Updated):**
    - $3^{10^{15}} \bmod 1000 = 1$, zero-padded to `001`.

---

## 4. Pending `00.problem_solving_guide` Sync Queue Additions

*(Do NOT edit `00.problem_solving_guide.tex` yet; queue for Phase E5.2)*
- **Modular Fractions & $p$-adic Valuation `(non_p_prod, zero_count)`** (`m02`, Sec 2.4): Signal = *"running product or ratio modulo prime $p$ where factors can be divisible by $p$"* $\to$ track `(non_p_prod, zero_count)`.
- **Longest Subarray Sum Divisible by $K$** (`m02`, Sec 3.2): Signal = *"longest subarray with sum divisible by $K$ (with negatives)"* $\to$ `first_idx[safe_mod(P[i], K)]`.
- **Nested Non-Coprime Power Towers** (`m02`, Sec 2.8 / Ex 4.1): Signal = *"$a^{b^c} \bmod n$ where $\gcd(a, n) > 1$"* $\to$ Generalized Euler with saturating threshold `x < m ? x : m + (x % m)`.

---

## 5. Sanity Check Results

- `python3 learning_materials/verify_learning_materials.py learning_materials/02.modular_arithmetic.tex --strict-dir`: **PASS (0 errors, 0 warnings)**.
- Clean Directory Policy verified: zero temporary or auxiliary files inside `learning_materials/`.
