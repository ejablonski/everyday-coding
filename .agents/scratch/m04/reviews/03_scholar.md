## Reviewer Report: The Scholar — learning_materials/04.sequences_and_series.tex

### `[BLOCKER]`
None. Every core closed-form identity, worked numerical calculation, diagram trace, and exercise answer in the file is arithmetically sound; however, several unstated preconditions, a missing proof, an ambiguous sign condition, and premature overflow in `geometric_sum` require attention under `[MAJOR]`.

### `[MAJOR]`
- **Location:** Line 419 | **Issue/Proposal:** Membership test for an arithmetic progression states "$x$ appears if and only if $(x - a_1)$ is an exact non-negative multiple of $d$ (for $d > 0$, or non-positive for $d < 0$)," which conflates the sign of $x - a_1$ with the sign of the multiplier $n - 1 \ge 0$ (for $d = -3$, a "non-positive multiple of $d$" literally means $k \cdot (-3)$ with $k \le 0$, yielding $\ge 0$, the opposite direction). | **Fix/Justification:** Rewrite unambiguously as: for $d \neq 0$, $x$ appears iff $d \mid (x - a_1)$ and $\frac{x - a_1}{d} \ge 0$ (i.e., $x - a_1 = k d$ for some integer $k \ge 0$); also note that for $d = 0$, $x$ appears iff $x = a_1$.
- **Location:** Line 565–593 | **Issue/Proposal:** Nicomachus's identity $\sum_{i=1}^{n} i^3 = \bigl(\frac{n(n+1)}{2}\bigr)^2$ is asserted as "always" true solely from a 4-row table ($n = 1, 2, 3, 4$) with zero proof or derivation, contradicting the chapter's promise to derive all five classic sums. | **Fix/Justification:** Add a concise 4-line inductive proof—base case $n = 0$ (or $n = 1$) and step $\bigl(\frac{k(k+1)}{2}\bigr)^2 + (k+1)^3 = (k+1)^2 \frac{k^2 + 4k + 4}{4} = \bigl(\frac{(k+1)(k+2)}{2}\bigr)^2$—or note the analogous $(k+1)^4 - k^4$ telescoping derivation.
- **Location:** Line 653 | **Issue/Proposal:** "If $|r| \ge 1$, the terms never shrink to zero and the infinite series diverges" is factually false when $a = 0$, since $\sum_{i=0}^{\infty} 0 \cdot r^i = 0$ converges for every $r$. | **Fix/Justification:** State the precondition $a \neq 0$: "For $a \neq 0$, if $|r| \ge 1$, the terms never shrink to zero and the infinite series diverges."
- **Location:** Line 653 vs. Line 402 & Line 1480 | **Issue/Proposal:** Internal notation collision: $S_n$ is defined as the sum of the first $n$ terms ($a_1 + \dots + a_n$) in Section 2.1, Section 2.2, and the Glossary, but line 653 writes $S_n = a\frac{1 - r^{n+1}}{1 - r}$ for the $(n+1)$-term sum $\sum_{i=0}^{n} a r^i$. | **Fix/Justification:** Distinguish the 0-based partial sum explicitly (e.g., denote the sum up to exponent $n$ as $G_n$ or explicitly write "$S_n = \sum_{i=0}^{n} a r^i$ ($n + 1$ terms)" and note both conventions in the Glossary).
- **Location:** Line 1229–1245 & Line 1185 | **Issue/Proposal:** `geometric_sum(a, r, n)` omits the precondition $|r^{n+1}| \le 2^{63} - 1$ (and $n < \texttt{INT64\_MAX}$ for `exp = n + 1`), causing premature signed overflow even when the exact sum fits in `std::int64_t` (e.g., $a=1, r=2, n=62$ where the sum is $2^{63}-1$, or $a=1, r=10, n=18$ where the sum is $\approx 1.11 \times 10^{18}$); additionally, the $O(\log n)$ time bound is stated without prose justification and is undefined at $n = 0$. | **Fix/Justification:** Document the precondition $|r^{n+1}| \le 2^{63}-1$ (noting why $r^{n+1}-1$ is roughly $|r-1|\times$ larger than the sum), justify $O(\log(n+1))$ via halving `exp` on each loop iteration (with `\modlink` to Module 02 for binary exponentiation), and mention that $O(\log n)$ divide-and-conquer or modular arithmetic avoids the premature numerator overflow.
- **Location:** Line 811–819 & Line 867 | **Issue/Proposal:** The 2D Prefix Sum formula box omits the base cases $P[0][c] = P[r][0] = 0$ and query preconditions $0 \le r_1 \le r_2 < R,\; 0 \le c_1 \le c_2 < C$, and Figure 3 (line 867) mislabels the 0-based padded indices `0`, `r_1`, `c_1` as "1-based padded prefix boundaries in $P$." | **Fix/Justification:** Add the boundary conditions and coordinate preconditions directly to the formula box, and change line 867 to "Grid lines show 0-based padded prefix-table indices in $P$."
- **Location:** Line 962 & Line 971–978 | **Issue/Proposal:** Difference array initialization states $D[i] = A_0[i] - A_0[i-1]$ for "$i \ge 1$" without capping at $i \le N - 1$ (at $i = N$, $A_0[N]$ is out of bounds; $D[N] = 0$), and the formula box omits the query/update domain $0 \le L \le R < N$ and $0 \le i < N$. | **Fix/Justification:** Specify $D[0] = A_0[0]$, $D[i] = A_0[i] - A_0[i-1]$ for $1 \le i \le N - 1$, and $D[N] = 0$, alongside $0 \le L \le R < N$ and $0 \le i < N$.
- **Location:** Line 1404 | **Issue/Proposal:** The triage rule "$N \le 10^6$ and $Q \ge 10^5 \to O(QN)$ fails" is mathematically false for small $N$ (e.g., $N = 10,\; Q = 10^5 \implies QN = 10^6$, which is well within limits). | **Fix/Justification:** Replace with a product threshold: "$N \cdot Q > 10^8$ (e.g., $N, Q \sim 10^5$) $\to O(QN)$ fails; use $O(N + Q)$ Prefix Sums or Difference Arrays."
- **Location:** Line 385 | **Issue/Proposal:** The Foundations comparison table lists "Closed-form formula | $O(1)$ | Max Safe $N \sim 10^{18}$" without qualifying that $N \sim 10^{18}$ requires modular arithmetic or arbitrary-precision integers (in `std::int64_t`, $\sum i$ overflows at $n = 2^{32}$, $\sum i^2$ at $n \approx 3.02 \times 10^6$, and $\sum i^3$ at $n = 77{,}936$). | **Fix/Justification:** Annotate "$\sim 10^{18}$ (mod $M$ / big-int)" in the table cell so readers do not assume 64-bit integer closed forms are safe at $N = 10^{18}$.

### `[EXPANSION]`
- **Location:** Section 2 (after Line 688) | **Issue/Proposal:** Add a concise subsection on the **Harmonic Series** $H_n = \sum_{i=1}^{n} \frac{1}{i} = \Theta(\log n)$ (with the classic power-of-two grouping proof showing $\frac{k}{2} + 1 \le H_{2^k} \le k + 1$). | **Fix/Justification:** $H_n = \Theta(\log n)$ is one of the most frequently invoked series in algorithm analysis (divisor loops, sieve complexity, randomized expected-cost bounds) and fills a major gap in a sequences-and-series chapter for programmers.
- **Location:** Section 2.4 (after Line 688) | **Issue/Proposal:** Add a brief derivation of the **Arithmetico-Geometric Series** $\sum_{i=0}^{n} i r^i$ and its convergent limit $\frac{r}{(1-r)^2}$ ($|r| < 1$) using the exact Shift-and-Subtract method already taught in Section 2.4. | **Fix/Justification:** Directly demonstrates how Shift-and-Subtract generalizes beyond pure geometric sums and establishes $\sum_{i=1}^{\infty} i / 2^i = 2$, the exact identity behind $O(N)$ bottom-up heap construction and geometric-distribution expectation.
- **Location:** Section 3.4 (after Line 1084) | **Issue/Proposal:** Add a short subsection or formula card on **2D Difference Arrays** ($+v$ at $(r_1, c_1)$ and $(r_2+1, c_2+1)$, $-v$ at $(r_1, c_2+1)$ and $(r_2+1, c_1)$, reconstructed via one $O(R \cdot C)$ 2D prefix sum). | **Fix/Justification:** Completes the discrete Fundamental Theorem of Calculus symmetry between Sections 3.1–3.2 (1D/2D Prefix Sums) and Section 3.4 (Difference Arrays) with minimal overhead.
- **Location:** Section 3.1 (after Line 796) | **Issue/Proposal:** Add a brief callout on the **Prefix-Sum Difference Reformulation** $\sum_{i=L}^{R} A[i] = K \iff P[R+1] - P[L] = K \iff P[L] = P[R+1] - K$ (and modulo-$M$ equivalence $P[R+1] \equiv P[L] \pmod M$). | **Fix/Justification:** This 3-line algebraic rewrite is the bridge from static range queries to $O(N)$ subarray counting (referencing the hash-table module via `\modlink` for the lookup structure, keeping Home vs. Consumer boundaries intact).

### `[MINOR]`
- **Location:** Line 319 & Line 657–661 | **Issue/Proposal:** Line 319 restricts $r^0 = 1$ to nonzero $r$, yet the geometric series formulas for $|r| < 1$ and $r \neq 1$ include $r = 0$ and implicitly rely on the series convention $0^0 = 1$ (matching `geometric_sum(a, 0, n) == a`). | **Fix/Justification:** Add a parenthetical note in Section 2.4 stating that in series notation $0^0 = 1$ by convention so the $i = 0$ term is always $a$.
- **Location:** Line 329 | **Issue/Proposal:** Floor is described as "Rounds *down* to the nearest integer" (imprecise phrasing; Glossary line 1486 correctly states "largest integer $\le x$"), and $\lfloor N / m \rfloor$ omits the precondition $N \ge 0,\; m \ge 1$. | **Fix/Justification:** Align wording with the Glossary ("greatest integer $\le x$") and specify positive integer $m \ge 1$ and $N \ge 0$.
- **Location:** Line 511–513 | **Issue/Proposal:** $S_n = \frac{n}{2}(a_1 + a_n)$ requires $n \ge 1$ (since $a_0$ is undefined in a 1-based AP), whereas $\frac{n(n+1)}{2}$ and $\frac{n}{2}(2a_1 + (n-1)d)$ hold for $n \ge 0$. | **Fix/Justification:** Add $(n \ge 1)$ next to $\frac{n}{2}(a_1 + a_n)$ or note $S_0 = 0$ for the empty sum.
- **Location:** Line 626 & Line 1477 | **Issue/Proposal:** Defining the common ratio as $r = a_{i+1} / a_i$ omits the precondition $a_i \neq 0$ (i.e., $a \neq 0,\; r \neq 0$). | **Fix/Justification:** Add "$(a_i \neq 0)$" or define via the multiplicative relation $a_{i+1} = r \cdot a_i$.
- **Location:** Line 1442 | **Issue/Proposal:** The Complexity Reference table lists "Telescoping sum collapse | $O(1)$ | $O(1)$" without noting the assumption that $f$ evaluates in $O(1)$ (and that stride-$k$ telescoping evaluates $2k$ boundary terms in $O(k)$). | **Fix/Justification:** Add "(for $O(1)$-time $f$, stride $1$)" to the "Use When" column.

---

### `[VERIFY-IN-PYTHON]` Appendix

The Coordinator should independently verify the following numerical traces, overflow thresholds, identities, and exercise answers in Python during Stage 2 and Stage 4:

1. **Overflow Thresholds & Bit-Width Bounds:**
   - Line 519: Verify `n * (n + 1) <= 2**63 - 1` for $n = 3{,}037{,}000{,}499$ and overflows at $n = 3{,}037{,}000{,}500$ ($\approx 3.04 \times 10^9$); verify `n * (n + 1) // 2 <= 2**63 - 1` for $n = 2^{32} - 1$ and overflows at $n = 2^{32}$.
   - Line 604 & Line 1587: Verify `n * (n + 1) * (2 * n + 1)` vs. `2**31 - 1` at $n = 1{,}023$ ($2{,}144{,}338{,}944$) and $n = 1{,}024$ ($2{,}150{,}630{,}400$), and exact sum $\sum_{i=1}^{1024} i^2 = 358{,}438{,}400$.
   - Line 604 & Line 1208: Verify `n * (n + 1) * (2 * n + 1)` vs. `2**63 - 1` ($\approx 1.66 \times 10^6$), reduced $\sum_{i=1}^{n} i^2$ vs. `2**63 - 1` ($\approx 3.02 \times 10^6$), and $\sum_{i=1}^{n} i^3$ vs. `2**63 - 1` at $n = 77{,}935$ (fits) vs. $n = 77{,}936$ (overflows).
   - Line 1231–1245: Verify `geometric_sum` premature overflow at $(a=1, r=2, n=62)$ and $(a=1, r=10, n=18)$ where the exact sum fits in `int64_t` but $r^{n+1} > 2^{63} - 1$.

2. **Worked Examples, Diagrams, and Inline Calculations:**
   - Line 431, 498, 527: AP $a_{100} = 302$ ($a_1=5, d=3$); $S_5 = 55$; sum of first $50$ odd numbers $= 2{,}500$.
   - Line 556–559 & 610: Power sums table for $n = 1..4$ and $\sum_{i=1}^{5} i^3 = 225$.
   - Line 677: Geometric sum $3 + 6 + 12 + 24 + 48 = 93$.
   - Line 745–780 (Fig. 2): $A = [1, 3, 4, 1, 5] \implies P = [0, 1, 4, 8, 9, 14]$, query $[2, 4] = 10$.
   - Line 805–809 & Line 1106–1120 (Ex. 4.2): $2 \times 2$ Inclusion-Exclusion trace and $3 \times 4$ matrix prefix table $P$ with query $(1,1)\text{--}(2,3) = 12$.
   - Line 930–932: Telescoping $\sum_{k=1}^{n} \frac{1}{k(k+1)} = \frac{n}{n+1}$ at $n = 3, 99, 999{,}999$.
   - Line 984–988 (Fig. 4): Difference array on $N = 5$ with $+3$ on $[1,3]$ and $+2$ on $[2,4] \implies A = [0, 3, 5, 5, 2]$.
   - Line 1095–1099 (Ex. 4.1): Staircase $N = 15 \to k = 5$ and $\lfloor (\sqrt{1+8N} - 1)/2 \rfloor$ against exact integer max $k$ for $N \in [0, 1000]$.
   - Line 1129–1136 (Ex. 4.3): Multiples of $3$ or $5$ below $1{,}000$: $166{,}833 + 99{,}500 - 33{,}165 = 233{,}168$.
   - Line 1155–1159 (Ex. 4.5): $A = [-2, 0, 3, -5, 2, -1] \implies P = [0, -2, -2, 1, -4, -2, -3]$, queries $[0,2]=1,\; [2,5]=-1,\; [0,5]=-3$.
   - Line 1168–1173 (Ex. 4.6): $A_0 = [10, 5, 8, 12, 6]$ with $+20$ on $[0,2]$, $+15$ on $[1,4]$, $-5$ on $[2,3] \implies A = [30, 40, 38, 22, 21]$.

3. **All 14 Exercise Solutions (Lines 1573–1658):**
   - **Ex 1:** $a_{25} = 127$; $142$ at $n = 28$.
   - **Ex 2:** $\sum_{i=11}^{30} i = 410$ via both Gauss pairing and prefix difference ($465 - 55$).
   - **Ex 3:** $n = 0 \to 0$, $n = 1 \to 1$; 32-bit numerator overflow at $n = 1{,}024$.
   - **Ex 4:** (1) $605$; (2) $16/3$; (3) $70$.
   - **Ex 5:** $A = [4, -2, 7, -3, 5] \implies P = [0, 4, 2, 9, 6, 11]$; queries $[1,3]=2,\; [0,4]=11,\; [2,2]=7$.
   - **Ex 6:** $3 \times 3$ grid prefix table $P$ (Rows $[0,0,0,0], [0,2,3,6], [0,6,7,12], [0,7,13,20]$) and query $(1,1)\text{--}(2,2) = 9$.
   - **Ex 7:** Exact rational identity $\sum_{k=1}^{n} \frac{2}{k(k+2)} = \frac{3}{2} - \frac{1}{n+1} - \frac{1}{n+2}$ for $n \in [1, 50]$ and value $\frac{175}{132}$ at $n = 10$.
   - **Ex 8:** Buggy `add_range(1, 3, +5)` on $n = 4$ yields $[0, 5, 5, 0]$ vs. fixed $[0, 5, 5, 5]$.
   - **Ex 10:** $N = 6$ with $+4$ on $[1,4]$ and $-2$ on $[3,5] \implies D = [0, 4, 0, -2, 0, -4, 2]$ and $A = [0, 4, 4, 2, 2, -2]$.
   - **Ex 12:** $A_0 = [10, 12, 15, 11, 14]$ with $+5$ on $[1,3]$ and $-3$ on $[0,2] \implies D = [7, 7, 3, -1, -2, 0]$ and $A = [7, 14, 17, 16, 14]$.
   - **Ex 13:** (2) $\sum_{i=0}^{4} 5(-1)^i = 5$ and $\sum_{i=0}^{5} 5(-1)^i = 0$; (3) $S_{100} = 900$.
   - **Ex 14:** $E(n) = \sum_{i=1}^{n} (2i)^2 = \frac{2n(n+1)(2n+1)}{3}$ for $n \in [0, 50]$ and $E(3) = 56$.

4. **Algorithmic Identities in Section 5:**
   - Verify `sum_squares(n)` early-division logic matches $\sum_{i=1}^{n} i^2$ with zero remainder across all $n \in [0, 1000]$.
   - Verify `geometric_sum(a, r, n)` matches direct summation for $a \in \{-3, 0, 1, 5\}$, $r \in \{-3, -2, -1, 0, 1, 2, 3\}$, and $n \in \{-1, 0, 1, \dots, 10\}$.
