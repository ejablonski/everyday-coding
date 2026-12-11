# Revision Brief — `m03` (`learning_materials/03.number_theory.tex`)

**Deliverable:** E2.2 | **Baseline:** 36 pages, 0 errors, 1 warning (`headheight=15pt`), `cpp_checked=8`  
**Stage 3A Specialists Required:** `cpp-engineer` (**YES**) + `diagram-artist` (**YES**)

---

## Clean-Slate Rewrite Scope (Charter Rule 5)

Preserve the canonical LaTeX visual shell, color palette, `tcolorbox` hierarchy, existing verified TikZ diagrams (with targeted fixes), `\modlink`/`\idxterm` conventions, and immutable historical Version History rows (removing only the verbatim duplicate `2026-11-29` row). **Scrap and rewrite from a clean whiteboard** the following fundamentally dry or crammed sections/subsections:

1. **Section 1 (Foundations: Divisibility, Primes, and Integers):** Replace sterile 1-sentence openers and bare bullet definitions with a tangible packing/grouping visual, prime "atoms" story, and Euclid's 5-line proof of infinitely many primes.
2. **FTA & Trial-Division Factorization (`old Sec 2.2`, now under Sec 2):** Replace the crammed 15-line summary with a prime-exponent-vector mental model, unpacked exponent rules (including $n=1$ empty product and union-of-primes indexing), Euclid's Lemma, and a full whiteboard trace of $O(\sqrt{n})$ trial-division factorization.
3. **Perfect Numbers (`old Sec 2.5`, now under Sec 2):** Replace the stiff dictionary definition with the 2,300-year Euclid–Euler story, the 2-line $\sigma$-product proof for $2^{p-1}(2^p - 1)$, and the open mystery of odd perfect numbers.
4. **Euler's Totient Special Cases & Multiplicative Rules (`old Sec 4.3`, now under Sec 2):** Replace the 4-bullet dump with joyful whiteboard derivations of $\phi(p^k)$, coprime multiplicativity, and Gauss's $\sum_{d \mid n} \phi(d) = n$ via fraction reduction.
5. **SPF Sieve (`old Sec 5.3`, now under Sec 3):** Replace the crammed 13-line blurb with a full "breadcrumb trail" whiteboard arc: step-by-step build trace on $N = 12$ (`std::iota`, `if (spf[j] == j)` guard, primes $> \sqrt{N}$), query trace on `60`, and expanding prime-power pairs into all $\tau(x)$ divisors.
6. **Worked Examples (`new Sec 4`):** Scrap sterile plug-in drills (including duplicate Ex 6.1 on `100` and Ex 6.6 on `90`) and write 6–7 high-value, mostly disguised cold-problem walkthroughs narrating the solver's inner monologue.

*(Also elevate all remaining narrative subsections—`overviewbox`, Divisor Symmetry, $\tau/\sigma$, GCD/coprimality, Euclidean Algorithm, LCM, $\phi(n)$ intuition, Eratosthenes Sieve, Segmented Sieve—to break the 9-in-a-row mechanical beat-template cadence and box stacking.)*

---

## Master Numbered Worklist (`[B#]`, `[M#]`, `[E#]`)

### Blockers (`[B1]`–`[B6]`)
- **`[B1]` (`segmented_sieve` UB & narrowing):** Fix `L + (p - rem)` signed 64-bit overflow UB near `INT64_MAX` (guard `if (rem != 0 && p - rem > R - L) continue;`) and avoid 32-bit `int` narrowing on `isqrt(R)` (keep `std::int64_t` and state/enforce the documented RAM domain cleanly).
- **`[B2]` (`totient_sieve` prose-to-code disconnect & dissonance):** Teach the **Batch Totient Sieve** conceptually (with hand trace on $N = 6$ or $N = 10$) explaining why `phi[p] == p` detects primes, why `p` loops up to `max_n` (not $\sqrt{N}$), why `m = p` is intentional (to set $\phi(p) = p - 1$, contrasting Eratosthenes' composite-erasing bug in Ex 6), and why total work is $\sum_{p \le N} \lfloor N/p \rfloor = O(N\log\log N)$.
- **`[B3]` (False even-composite claim, L389):** Change "every other even integer is divisible by $2$ and therefore composite" to "every even integer greater than $2$ is divisible by $2$ and therefore composite."
- **`[B4]` (Euler's Theorem missing precondition, L727):** Qualify "$a^{\phi(n)} \equiv 1 \pmod n$ whenever $\gcd(a, n) = 1$ (for $n \ge 1$)."
- **`[B5]` (Divergent sieve bound, L892):** Restrict the prime-reciprocal sum explicitly to primes $p \le \sqrt{N}$: $\sum_{p \le \sqrt{N}} \frac{1}{p} = \ln\ln\sqrt{N} + M + O(1/\ln N) = \ln\ln N + O(1)$.
- **`[B6]` (SPF off-by-one, L914 — confirmed in Python):** Replace $\lfloor \log_2(10^7) \rfloor \le 24$ with `23` ($2^{23} = 8{,}388{,}608 \le 10^7 < 16{,}777{,}216 = 2^{24}$).

### Majors (`[M1]`–`[M23]`)
- **`[M1]` (Canonical 9-section structure):** Consolidate old Sections 2, 3, and 4 as subsections under **Section 2 (Core Number Theory: Divisors, Factorization, GCD/LCM, and Euler's Totient)** so the chapter strictly follows canonical Sections 1–9 + 3 Back-Matter Sections.
- **`[M2]` (Preamble parity & 0-warnings):** Bump `headheight=22pt` (eliminating `fancyhdr` warning), set `\renewcommand{\arraystretch}{1.32}`, and move `\usepackage{hyperref}` after `\usetikzlibrary{...}` to match `canonical_preamble.tex`.
- **`[M3]` (Clean-slate voice & engagement overhaul):** Execute all 6 clean-slate rewrites above and break the mechanical `\painbeat -> \ahabeat -> \examplebeat -> formulabox -> watchoutbox -> tryitbox` cadence across the whole chapter with varied hooks (36-tile puzzle first, meshing gears / clock jumps, $252 \times 105$ room tiling first, beacon flashes, wax-tablet Eratosthenes, sliding spotlight).
- **`[M4]` (`6k ± 1` prose-to-code parity):** Add a 6-column remainder-mod-6 table in Section 2 (or before Section 5.1) deriving why only $6k-1$ and $6k+1$ can be prime for $n \ge 5$, and repurpose Ex 14 to test why composite $25 = 6(4)+1$ still needs trial division.
- **`[M5]` (Logarithm notation parity):** Define $\ln x$ (natural log, base $e \approx 2.718$) on first use and reconcile `prereqbox`'s $\log_2(\log_2 10^9) \approx 5$ with Mertens' $\ln\ln(10^9) \approx 3.03$.
- **`[M6]` (Multiplicative functions):** Explicitly define *multiplicative function* ($f(ab) = f(a)f(b)$ when $\gcd(a,b)=1$, checked on $\tau(12) = \tau(4)\tau(3) = 6$, $\sigma$, $\phi$) in Section 2.
- **`[M7]` (Zero-assumed-math glosses):** Gloss forward-referenced $\gcd$/$\operatorname{lcm}$ in the FTA subsection, and gloss `multiset`, `lattice-grid` (integer coordinate grid), `residue classes` (remainder cases), `TLE`, `MLE`, `SPF`, `Miller–Rabin`, and `Pollard's Rho` on first appearance.
- **`[M8]` (Euclidean GCD skipped steps):** Show the 1-step auto-swap for $a < b$ ($\gcd(105, 252) \to \gcd(252, 105)$) and write out the full 2-step halving chain $(a,b) \to (b,r) \to (r, b \bmod r)$.
- **`[M9]` ($\gcd/\operatorname{lcm}$ zero conventions):** Add "not both zero" for $\gcd$ (with convention $\gcd(0, 0) = 0$) and "$a, b \neq 0$" for $\operatorname{lcm}$ (with convention $\operatorname{lcm}(a, 0) = \operatorname{lcm}(0, b) = 0$) across text, Notation Box, and Glossary.
- **`[M10]` ($n = 1$ empty product & FTA exponent union):** State the empty-product convention ($k = 0 \implies \prod = 1$) for $n = 1$ so $\tau(1)=\sigma(1)=\phi(1)=1$ hold uniformly, and specify union-of-primes indexing ($a_p, b_p \ge 0$) for FTA divisibility and $\gcd/\operatorname{lcm}$.
- **`[M11]` (`get_divisors` $O(\sqrt{N})$ sorted output):** Implement the two-vector trick (`small` + reversed `large`) in `get_divisors` so sorted divisor output is genuinely $O(\sqrt{N})$ without needing `std::ranges::sort` (and briefly note $\tau(N) = o(N^\varepsilon)$).
- **`[M12]` (Segmented Sieve complexity derivation):** Derive $O((R-L+1)\log\log R + \sqrt{R}\log\log R)$ in 2–3 prose sentences in Section 3.
- **`[M13]` (Trial-division vs. Sieve count accuracy at $N=10^7$):** Clarify that $O(N\sqrt{N}) \approx 2 \times 10^{10}$ is the loose no-early-exit bound, while early-exit trial division is $\Theta(N^{3/2}/\ln N) \approx 1.3 \times 10^9$ ($\approx 4.3 \times 10^8$ with $6k\pm 1$) vs. exact $2.29 \times 10^7$ sieve marks.
- **`[M14]` (`fig:m03_divisor_symmetry` fixes):** Add $N \ge 2$ precondition ("no integer $2 \le a \le \lfloor\sqrt{N}\rfloor$ divides $N$") and narrow bottom card `text width` from `6.85cm` to `6.65cm` to fix tight right-border padding.
- **`[M15]` (Practical divisor/prime bounds & non-monotonicity):** Add a **Practical Bounds** callout ($\tau(N) \le 128$ at $10^5$, $240$ at $10^6$, $1{,}344$ at $10^9$, $6{,}720$ at $10^{12}$; $\omega(N) \le 9$ at $10^9$, $15$ at $10^{18}$; $\tau(N) \le 2\sqrt{N}$) and a `watchoutbox` warning that divisor/period predicates flip `T -> F -> T` (defeating Binary Search on Answer, closing `00A` L522/577/610/620).
- **`[M16]` (Cold-problem Pattern 4 — Harmonic Divisor Sieve):** Teach $O(M \log M)$ multiple iteration (`for d=1..M, for m=d..M step d`) in Section 3 and code it in Section 5 for batch $\tau/\sigma$ tables, max-GCD pair in an array, and reverse-iteration exact-GCD pair counting (`cnt[g] -= cnt[2g] + ...`).
- **`[M17]` (Cold-problem Multi-Element GCD & Capped LCM):** Add a subsection in Section 2 covering array/prefix-suffix GCD (identity `0`), the $O(\log A_{\max})$ bound on distinct prefix/subarray GCDs, difference invariance ($\gcd(a_1+x, \dots, a_n+x) = \gcd(a_1+x, |a_2-a_1|, \dots)$), and overflow-capped iterated LCM (`if (cur / g > limit / x)`).
- **`[M18]` (Batch divisor expansion & `is_prime` in `SpfFactorizer`):** Add `divisors(int x)` ($O(\log x + \tau(x))$ iterative expansion from prime-power pairs) and $O(1)$ `is_prime(int x)` to `SpfFactorizer`, and explain the expansion in Section 3.
- **`[M19]` (Exercise & Practice Sheet upgrades):** Disguise Ex 9 (`Triage`) parts (2)–(3) as real cold problems; replace Ex 12 (`Twist`) with a real algorithmic twist (capped iterated LCM or SPF divisor expansion); upgrade Ex 11 (`Debug`) to a non-spoiled bug; wrap Ex 3 in the 100-lockers puzzle hook; ensure Worked Example for Segmented Sieve uses `[30, 50]` (triggering `max(p^2, ...)` at $p=7$).
- **`[M20]` (Layout, float & box-stacking hygiene):** Add `\Needspace*{12\baselineskip}` before `Quick Reference: Keyword-to-Tool Mapping`; explicitly reference `Figure~\ref{fig:m03_divisor_symmetry}` in prose and keep lead-in lines attached to their `formulabox`; add 2–3 line narrative bridges between adjacent boxes.
- **`[M21]` (Module-prefixed labels):** Rename all non-`sol:` labels to `fig:m03_divisor_symmetry`, `fig:m03_euclid_tiling`, `fig:m03_sieve_matrix` (and prefix any new labels with `m03_`).
- **`[M22]` (`\idxterm` expansion & hygiene):** Expand `\idxterm{...}` from 6 to 14–18 clean Title Case, max 2-level, `makeindex`-safe entries (fix `Sieve!of Eratosthenes` $\to$ `Sieve!Eratosthenes`, split `Euclidean Algorithm (GCD/LCM)`).
- **`[M23]` (Glossary & Version History):** Add missing Glossary terms/symbols (`q, r`, `\sum`, `a \bmod b`, *Division Algorithm*, *Fundamental Theorem of Arithmetic*, *Proper Divisor*, *Harmonic Sum*, *Legendre's Formula*, *Linear Diophantine Equation*, *Miller–Rabin*) and remove the accidental verbatim duplicate `2026-11-29` Version History row.

### Expansions (`[E1]`–`[E9]`)
- **`[E1]` (Euclid's Infinitude of Primes):** 5-line proof ($P = p_1\cdots p_k + 1$) in Section 1.2.
- **`[E2]` (Legendre's Formula):** $v_p(n!) = \sum_{k \ge 1} \lfloor n / p^k \rfloor$ in $O(\log_p n)$ with layer-counting proof, trailing-zero / $\binom{n}{k}$ applications, and overflow-free `legendre_vp` C++23 helper.
- **`[E3]` (Euclid's Lemma + Linear Diophantine Equations):** Euclid's Lemma ($p \mid ab \implies p \mid a \lor p \mid b$) plus Bézout reachability & $ax + by = c$ solvability/general solution (recapping Extended Euclid in 2–3 sentences with `\modlink{m02}{Module~02}`).
- **`[E4]` (Euclidean Fibonacci worst case):** 3-sentence aside showing consecutive Fibonacci numbers force $q = 1$ at every step.
- **`[E5]` (Euler's $O(N)$ Linear Sieve + odd-only/bit-packed note):** Derive how Linear Sieve marks each composite once via its SPF (stopping when `p | i`), and note odd-only/bit-packed Eratosthenes scaling to $N \le 10^8$ in $\sim 6$ MB RAM.
- **`[E6]` (Deterministic 64-Bit Miller–Rabin Primality):** Teach the witness test ($n - 1 = 2^s d$, checking $a^d \equiv 1$ or $a^{2^r d} \equiv -1 \pmod n$ via `\modlink{m02}{Module~02}` modular exponentiation + 12-prime deterministic base set for 64-bit unsigned integers) and include a clean, overflow-safe C++23 implementation.
- **`[E7]` (Code idiom explanations & Disguised-Clue monologue):** Explain `abs_u64` and `isqrt`'s `while` adjustment in plain English before the code; add a "How to Spot Disguised Number Theory" monologue in Section 6.
- **`[E8]` (2 new TikZ diagrams):** `fig:m03_spf_chain` (`spf[]` jump chain $60 \to 30 \to 15 \to 5 \to 1$) and `fig:m03_segmented_sieve` (base primes $\le \sqrt{R}$ mapping onto shifted window $[L, R]$).
- **`[E9]` (`00.problem_solving_guide.tex` Sync Queue items — emitted in `writer_handoff.md`):** Queue Harmonic Divisor Sieve, Difference-Invariant & Prefix/Suffix GCD, Legendre's Formula, and Deterministic 64-bit Miller–Rabin.

---

## Stage 3A — C++23 Worklist (`cpp-engineer`, `C++ Work Needed: YES`)

Produce `.agents/scratch/m03/stage3/sec5_code.tex` and `.agents/scratch/m03/stage3/cpp_test_report.md` with standalone, `#include`-complete, `g++ -std=c++23 -Wall -Wextra -Werror` tested listings:

1. **Listing 5.1 — Primality Testing (`is_prime` via $6k \pm 1$) + Deterministic 64-Bit Miller–Rabin (`is_prime_u64`):** (`[M4]`, `[E6]`) Use `__uint128_t` (with a note or clean helper `mul_mod_u64` / `pow_mod_u64`) and the deterministic 12-prime base set `{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}` for `std::uint64_t`.
2. **Listing 5.2 — Extracting All Divisors in Sorted $O(\sqrt{N})$ Order (`get_divisors`):** (`[M11]`) Two-vector trick (`small` + reversed `large`) — zero sorting needed!
3. **Listing 5.3 — Prime Factorization in $O(\sqrt{N})$ (`prime_factorize`) + Legendre's Formula (`legendre_vp`):** (`[E2]`) Include overflow-free `while (n >= p) { n /= p; ans += n; }` for $v_p(n!)$.
4. **Listing 5.4 — Euclidean GCD, Overflow-Safe LCM & Capped Iterated LCM (`gcd_u64`, `lcm_u64`, `capped_lcm`):** (`[M17]`) Include `abs_u64`, zero-safe `lcm`, and `capped_lcm(span<const int64_t>, int64_t limit)` using `cur / g > limit / x`.
5. **Listing 5.5 — Sieve of Eratosthenes (`sieve_primes`) & Euler's Linear Sieve (`linear_sieve`):** (`[E5]`, Minor) Fix `int` loop overflow (`std::size_t` / `std::int64_t` indices) and include clean Linear Sieve returning primes + `spf`.
6. **Listing 5.6 — `SpfFactorizer` (`factorize`, `divisors`, `is_prime`):** (`[M18]`) Add $O(\log x + \tau(x))$ `divisors(int x)` iterative expansion and $O(1)$ `is_prime(int x)`.
7. **Listing 5.7 — Segmented Sieve (`segmented_sieve`):** (`[B1]`) Fix `L + (p - rem)` overflow UB near `INT64_MAX` (`if (rem != 0 && p - rem > R - L) continue;`) and keep `limit` in `std::int64_t` (no 32-bit `int` narrowing).
8. **Listing 5.8 — Harmonic Divisor Sieve (`divisor_tables` + `max_gcd_pair` / `count_exact_gcd_pairs`):** (`[M16]`) Clean $O(M \log M)$ multiple-iteration patterns.
9. **Listing 5.9 — Euler's Totient: Single Query (`compute_totient`) & Batch Sieve (`totient_sieve`):** (`[B2]`, Minor) Strip factor `2` first and step `p += 2` in `compute_totient`, and use safe `std::size_t` / `std::int64_t` indices in `totient_sieve`.

*(Also include brief LaTeX comments above each listing noting exact function signatures, invariants, and preconditions so `prose-writer` maintains 100% Prose-to-Code Parity.)*

---

## Stage 3A — Diagram Worklist (`diagram-artist`, `Diagram Work Needed: YES`)

Produce `.agents/scratch/m03/stage3/diagrams.tex` and `.agents/scratch/m03/stage3/diagram_report.md` (visually verified via `pdflatex` + `pdftoppm -png -r 150` in `<external_temp_dir>`, using only active preamble TikZ libraries `arrows.meta,positioning,decorations.pathreplacing`):

1. **Update `fig:m03_divisor_symmetry` (`[M14]`, `[M21]`):** Rename label from `fig:divisor-symmetry`, add $N \ge 2$ precondition ("If no integer $2 \le a \le \lfloor\sqrt{N}\rfloor$ divides $N$, then $N$ is guaranteed prime"), and narrow bottom card `text width` from `6.85cm` to `6.65cm`.
2. **Rename existing figures (`[M21]`):** `fig:m03_euclid_tiling` and `fig:m03_sieve_matrix` (verify clean rendering, zero collisions).
3. **New `fig:m03_spf_chain` (`[E8]`):** Compact TikZ array-pointer diagram showing `spf[]` lookups along the $O(\log x)$ jump chain $60 \xrightarrow{\div 2} 30 \xrightarrow{\div 2} 15 \xrightarrow{\div 3} 5 \xrightarrow{\div 5} 1$, illustrating how each division peels off the smallest prime factor.
4. **New `fig:m03_segmented_sieve` (`[E8]`):** Clean TikZ diagram mapping base primes $p \in \{2, 3, 5, 7\} \le \sqrt{50}$ via $\text{start}(p) = \max(p^2, \lceil L/p \rceil p)$ onto the shifted window $[30, 50]$ (`index = m - 30`), explicitly highlighting $p = 7$ where $p^2 = 49 > 35 = \lceil 30/7 \rceil \cdot 7$ so the `max(p^2, ...)` guard is visually obvious!

---

## Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

1. Restructure into canonical **Front Matter + Sections 1–9 + 3 Back-Matter Sections** (`[M1]`) and align preamble (`[M2]`).
2. Execute all 6 **Clean-Slate Rewrites** and elevate all remaining subsections (`[M3]`), fixing all mathematical blockers (`[B2]`–`[B6]`) and majors (`[M4]`–`[M15]`, `[M16]`–`[M18]`, `[E1]`–`[E7]`).
3. Embed `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code and Diagram Parity; ensure every figure is referenced in prose (`[M20]`, `[M21]`).
4. Upgrade inline `tryitbox` drills (6–8 drills) and Practice Sheet (5–6 mixed cold-start drills across all 6 modes: `Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`) (`[M19]`). Include minor polish items (`sigma` overflow note, `lcm` overflow/zero note, Inclusion-Exclusion $P_S \mid n$ note, general divisibility $0 \mid 5$, Solution 9(1) variables).
5. Expand `\idxterm{...}` to 14–18 canonical entries (`[M22]`), complete Glossary (`[M23]`), remove duplicate `2026-11-29` Version History row, and append one print-native `2026-12-11` Version History row.
6. Emit `stage3/writer_handoff.md` mapping every `[B#]`/`[M#]`/`[E#]` ID, listing all newly added numerical calculations for Stage-4 Python auditing, and listing exact `00.problem_solving_guide.tex` Sync Queue bullets (`[E9]`).
