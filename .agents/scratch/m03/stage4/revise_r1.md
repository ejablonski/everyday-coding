# Stage 4 Round-1 Consolidated Revision List — `m03` (`learning_materials/03.number_theory.tex`)

**Round-1 Verdicts:** `post-human`: **REVISE** (2 items) | `post-scholar`: **REVISE** (2 items) | `post-tech-visual`: **PASS** (0 items)  
**Stage-3A Re-Run Needed:** **NO** (0 C++23 or TikZ diagram defects — launch `revision-writer` directly in Round 2).

## Required Surgical Fixes in `learning_materials/03.number_theory.tex`

1. **[R1-1] Count Mismatch in Euler's Totient Identities (`post-human`, `NEW-REGRESSION`, Lines 871–896):**
   - Line 871 promises *"Four structural identities fall right out of this formula"*, but only **three** numbered identities follow (`1. Primes and Prime Powers`, `2. Multiplicativity`, `3. Gauss's Divisor Sum Identity`).
   - **Fix:** Change *"Four structural identities"* to *"Three structural identities"* (or split item 1 into separate items for $\phi(p)$ and $\phi(p^k)$ so the stated count matches the numbered list).
2. **[R1-2] Concrete Trace for Euler's Linear Sieve (`post-human`, `THIN-OR-DRY` / `[E5]`, Line 1008):**
   - Euler's Linear Sieve is compressed into a single dense paragraph with zero numerical trace, leaving the break rule (`p > spf[i]`, stopping right after `p | i`) abstract and referencing `spf[]` before Pattern 2 introduces it.
   - **Fix:** Expand cleanly into two breathable paragraphs (4–5 lines each) adding a crisp trace on `i = 4` (`spf[4] = 2`, marks `4 * 2 = 8` then breaks before `p = 3` so `12` is skipped) and `i = 6` (`spf[6] = 2`, marks `6 * 2 = 12` once by its true smallest prime factor `2`), plus a brief parenthetical pointer to Section 3.2 for `spf[]`.
3. **[R1-3] Distinct Prefix-GCD Bound Off-by-One & Positivity Precondition (`post-scholar`, `NEW-REGRESSION` / `[M17]`, Line 827):**
   - Section 2.7 Item 2 claims "at most $\lfloor \log_2 A_{\max} \rfloor + 1$ distinct GCD values---at most $31$ distinct values for $A_{\max} \le 10^9$", but $2^{29} = 536{,}870{,}912 \le 10^9 < 2^{30}$, so $\lfloor \log_2(10^9) \rfloor + 1 = 30$ (not `31`), and the bound assumes positive elements $1 \le a_i \le A_{\max}$ (a leading $0$ adds at most one extra state).
   - **Fix:** State positive elements $1 \le a_i \le A_{\max}$, change `31` to `30`, and optionally note that a leading $0$ adds at most one extra value.

## Required Coordinator Update in Stage 4 Round 2

4. **[R1-4] Python Audit Completeness (`post-scholar`, `[VERIFY-IN-PYTHON]`, Lines 827 & 1392–1408):**
   - Add explicit Python verification for (a) $\lfloor \log_2(10^9) \rfloor + 1 = 30$ ($2^{29} \le 10^9 < 2^{30}$), (b) Euler's Linear Sieve trace on $i = 4, 6$, and (c) Example 4.4 ($\phi(60) = 16$ and exact 16-element coprime list $\{1, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 49, 53, 59\}$) to `stage4/python_audit_summary.md`.
