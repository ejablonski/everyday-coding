# Stage 2 Revision Brief — `m02` (`learning_materials/02.modular_arithmetic.tex`, Deliverable E1.3)

- **Baseline:** 41 pages (`0` errors, `0` warnings; `30/30` pre-rewrite Python checks passed).
- **Stage 1 Blockers:** `0` across all 5 personas.
- **Stage 3A Specialists Required:** `cpp-engineer`: **YES** | `diagram-artist`: **YES** (`2` new TikZ diagrams).
- **Governing Mandate:** Uncapped earned depth (zero numeric page/subsection caps), crisp 4–5 rendered PDF line (~60–80 word) paragraph rhythm, warm "human teaching another human at a whiteboard" voice, strict Prose-to-Code Parity, print-native prose (zero interactivity wording), platform-agnostic wording.

---

## 1. Clean-Slate Rewrite Scope (Charter Rule 5)

- **Preserve the Shell:** Canonical LaTeX preamble & color palette, `tcolorbox` visual hierarchy, top-level structure (**Front Matter + Sections 1–9 + 3 Back-Matter Sections**), the 4 existing collision-free TikZ figures (`fig:m02_mod_clock`, `fig:m02_bin_exp`, `fig:m02_crt_clocks`, `fig:m02_residue_buckets`), verified C++23 core logic (upgraded in Stage 3A), `\modlink`/`\idxterm`/label conventions, and immutable historical **Version History** rows.
- **Scrap & Rewrite Fresh From a Blank Whiteboard:** Discard dry, formulaic legacy prose across **Sections 1–4** (especially the 6 sections flagged `[CLEAN-SLATE REWRITE]` by The Human: Sec 2.1, Sec 2.3 tail, Sec 2.4 tail, Sec 2.6, Sec 3, and Sec 4), plus flat openers in Sec 1.1–1.2, 2.2–2.5, and terse intros in Sec 5–6.
- **Target Expanded Subsection Architecture (Sections 2 & 3):**
  - **Sec 2.1:** Why $+, -, \times$ Preserve Remainders — and Why Division Splits Buckets
  - **Sec 2.2:** Modular Binary Exponentiation ($O(\log b)$)
  - **Sec 2.3:** Modular Inverses: Coprime Cancellation, Fermat's Little Theorem & Extended Euclid
  - **Sec 2.4 (Dedicated):** General Linear Congruences ($ax \equiv b \pmod m$) & Modular Fractions
  - **Sec 2.5 (Dedicated):** $O(N)$ Batch Modular Inverses & Montgomery's Trick
  - **Sec 2.6:** Chinese Remainder Theorem — Sunzi's Soldiers & Independent Switches
  - **Sec 2.7 (Dedicated):** Generalized Non-Coprime Pairwise CRT
  - **Sec 2.8:** Euler's Totient, Multiplicative Order & Generalized Euler's Theorem
  - **Sec 2.9:** Real-World Systems Applications (ISBN-10 Detective Trace & Tiny-Prime RSA)
  - **Sec 3.1:** Residue-Class Wildcard Bucketing (`i % k` Periodicity & Non-Monotonicity)
  - **Sec 3.2 (Dedicated):** Prefix-Sum Mod-$K$ Divisibility with Negatives (Counting & Longest)
  - **Sec 3.3 (Dedicated):** Finite-State Cycle Period Skipping ($\mu, \lambda$ Lollipop)
  - **Sec 3.4 (Dedicated):** Streaming Huge Decimal Strings (Horner) & Repunits

---

## 2. Stage 3A — C++23 Worklist (`cpp-engineer`)

- **[M1] Add `solve_linear_congruence(a, b, m)` to Listing 2:** Implement general $ax \equiv b \pmod m$ handling negative `a, b`, `g = gcd(|a|, m)`, `g | b` solvability check, and the degenerate `m | a` (`g == m`) case (returning `{0, 1}` when `m | b`, `std::nullopt` otherwise). Signature returns `std::optional<std::pair<std::int64_t, std::int64_t>>` (`{x0, m / g}`). *(Programmer, Scholar)*
- **[M2] Prose-to-Code Parity & Comments in Listings 2, 4, 5:**
  - Listing 2 (`solve_crt`): Add an inline comment explaining why reducing `cur_m % mod` and `cur_r % mod` preserves `g` and `u mod (mod / g)` while preventing subtraction overflow. Sync complexity comment to `O(log(min(|a|, |b|) + 2))` and canonical inverse range comment to `[1, m - 1]`. *(Naive Reader, Scholar)*
  - Listing 4 (`smallest_repunit_divisible_by`): Document the `k <= (INT64_MAX - 1) / 10` (`~9.22e17`) arithmetic overflow ceiling alongside the `k <= 10^7` runtime note. *(Programmer, Scholar)*
  - Listing 5 (`batch_inverses_1_to_n`): Align recurrence expression with prose (`((up - q) * prev) % up` or explicit equivalence comment). *(Naive Reader)*
- **[M3] Listing 5 Hygiene & Edge-Case Hardening:**
  - Add `#include <cstddef>` for explicit IWYU (`std::size_t`).
  - Cache normalized `v` in `res[i]` during the forward pass of `batch_inverses_arbitrary` to halve hardware divisions.
  - Replace `'\0'` sentinel in `has_wildcard_period` with `std::vector<int> bucket(k, -1)` storing `static_cast<unsigned char>(s[i])` so embedded NUL bytes cannot collide. *(Programmer)*
- **[M4] Live Compile & Unit-Test Gate:** Compile all 5 standalone listings with `g++ -std=c++23 -Wall -Wextra -Werror` and run live edge-case + randomized stress tests (`0, 1`, negatives, `INT64_MIN`, max-range 64-bit `mul_mod`, `m | a` linear congruences, non-coprime/inconsistent CRT, embedded NUL in `has_wildcard_period`).

---

## 3. Stage 3A — Diagram Worklist (`diagram-artist`) — `Diagram Work Needed: YES`

- **[E1] New TikZ Lollipop ($\rho$-Shape) Diagram (`\label{fig:m02_cycle_lollipop}`):** Illustrate $f(x) = (x^2 + 3) \bmod 11$ from $x_0 = 0$: handle $0 \to 3 \to 1$ ($\mu = 2$ steps) entering the 3-cycle $1 \to 4 \to 8 \to 1$ ($\lambda = 3$), clearly labeling handle $\mu = 2$, cycle $\lambda = 3$, cycle-entry node $1$, and the skip formula $\mu + ((K - \mu) \bmod \lambda)$. Placement: Section 3.3 (cross-referenced from Section 2.8's Euler lollipop). *(Human)*
- **[E2] New TikZ Montgomery's Trick Peel-Off Diagram (`\label{fig:m02_montgomery_peel}`):** Visually trace inverting `[2, 3, 5, 4] mod 7` via forward prefix products `[2, 6, 2, 1]`, one expensive modular inverse at the right end (`1^{-1} = 1`, or pick `[2, 3, 5, 2] mod 7` whose total product is `4` so the single inverse `4^{-1} = 2` is visibly non-trivial!), and cheap $O(1)$ backward peel-off multiplications recovering `[4, 5, 3, 4]`. Placement: Section 2.5. *(Human)*
- *Constraint:* Preserve the 4 existing verified diagrams (`fig:m02_mod_clock`, `fig:m02_bin_exp`, `fig:m02_crt_clocks`, `fig:m02_residue_buckets`) untouched.

---

## 4. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

### Voice, Engagement & Clean-Slate Narrative (The Human + E1.3 Leads)
- **[M5] Curated Openers & No Cold `notationbox` Walls:** Never open a subsection directly with a `notationbox` table before a curiosity hook. Replace flat openers in Overview, Sec 1.1 ("Today is Tuesday—what day is 10,000 days from now?"), Sec 1.2 (visceral `25!` / `int64_t` wrap-around disaster), Sec 2.2 (discovering binary exponentiation by gluing powers of 2 like $13 = 8+4+1$), Sec 2.3 (undoing a scrambled clock cipher + "sticky-note" invention of the forward `ext_gcd` table), Sec 2.6 (historical 3rd-century *Sunzi Suanjing* soldiers riddle), and Sec 2.8 ("last digit of $7^{7^7}$?"). Remove mechanical template labels (`The Problem:`, `The "Aha!" Insight:`, `Mini-Example First:`). *(Human, E1.3)*
- **[M6] Clean-Slate Sec 2.1 (Bucket Splitting & Safe Subtraction):** Rewrite as a whiteboard mystery marveling at throwing away 99.9% of a number mid-multiply, then include a visual side-by-side **Bucket Splitting** trace comparing halving $[2] = \{2, 6, 10, 14\} \pmod 4$ (splits into $1, 3$—broken!) vs. dividing $[3] \pmod 7$ by $2$ via $2^{-1} = 4$. State the $2m - 1 \le \text{INT64\_MAX}$ precondition on `(r1 - r2 + m) % m` (noting branch-safe `d = r1 - r2; if (d < 0) d += m;`). Derive $(a \bmod (bm)) / b$ in 2 lines with $b > 0$ precondition + check $(14/2) \bmod 4 = (14 \bmod 8)/2 = 3$. Fix Ex 2 hint cognitive dissonance (explain why adding odd $M$ makes halving legal without over-scaffolding). *(Human, Naive Reader, Scholar, Programmer)*
- **[M7] Clean-Slate Sec 2.4 & 2.5 (Unpack Linear Congruences, Modular Fractions & Batch/Montgomery Inverses):**
  - **Sec 2.4:** Dedicated subsection for $ax \equiv b \pmod m$ with the "frog jumping $a$ stones on an $m$-stone ring" mental model explaining $g = \gcd(a, m)$ solutions iff $g \mid b$, explicit degenerate $m \mid a$ case ($g = m$), plus a practical **Modular Fractions (`P * Q^(-1) mod p`) & $p$-adic Valuation `(non_p_prod, zero_count)`** note for rational DP / sliding-window divisions. *(Human, Scholar, Programmer)*
  - **Sec 2.5:** Dedicated subsection for $O(N)$ batch inverses $1 \dots N \bmod p$ (explicitly proving why primality of $p$ + $2 \le i < p \implies 1 \le p \bmod i < i$, matching Listing 5) and Montgomery's Trick ("why one crate beats $N$ individual shipments" + `fig:m02_montgomery_peel` + $O(N + \log p)$ complexity + 1-clause composite-$m$ generality note). *(Human, Naive Reader, Scholar, E1.3)*
- **[M8] Clean-Slate Sec 2.7 (Dedicated Non-Coprime Pairwise CRT):** Start with a vivid impossible schedule (4-hour odd bus vs. 6-hour even train), narrate $x = r_1 + m_1 t$ ("freeze clock 1, jump by $m_1$ until clock 2 clicks"), show the 1-line substitution proving $m_{\text{new}} = \operatorname{lcm}(m_1, m_2)$, bridge directly to Listing 2's `cur_m % mod` / `cur_r % mod` reduction, add the $n_i \ge 2$ precondition to the coprime CRT switch box, state the $k$-congruence pairwise solvability criterion, and fix the runtime bound to $O(k + \log \prod_{i=1}^k m_i)$ (noting $\log a + \log b = \log(ab)$ and why $k$ identical moduli take $\Theta(k \log M)$). *(Human, Naive Reader, Scholar)*
- **[M9] Deepen Sec 2.8 (Multiplicative Order & Generalized Euler):**
  - Teach **Multiplicative Order** $\operatorname{ord}_n(a)$ and prove $\operatorname{ord}_n(a) \mid \phi(n)$ (3-line division-algorithm proof + $7^4 \equiv 1 \pmod{100}$ example) directly in prose so Ex 14 feels earned; move `\idxterm{Multiplicative Order}` here from Glossary. *(Human, Scholar, Visual)*
  - Expand **Generalized Euler's Theorem** with a visceral "poisoned shared factor" walkthrough showing why non-coprime powers enter a lollipop tail and never return to $1$, show the 1-line algebra $B = q\phi(n) + r = (\phi(n) + r) + (q - 1)\phi(n)$, include Scholar's 4-line prime-power + CRT proof sketch, and add an explicit **Watch Out** bullet guarding `a % p == 0` under Fermat exponent reduction ($0^B \equiv 0$, not $0^0 = 1$) + saturating-threshold pattern `x < m ? x : m + x % m`. *(Human, Naive Reader, Scholar, Programmer, E1.3)*
- **[M10] Clean-Slate Sec 2.9 (Real-World Systems):** Scrap the compressed bullet dump; tell two vivid mini-stories—a live mistyped/transposed **ISBN-10 detective trace** showing why modulus $11$ being prime catches adjacent swaps, and a **tiny-prime RSA lock-and-key trace** on $p = 3, q = 11$ ($n = 33, \phi(33) = 20, e = 3, d = 7$). Remove `\renewcommand{\arraystretch}{1.15}` from the Checksum table so it breathes at canonical `1.32`. *(Human, Visual, E1.3)*
- **[M11] Clean-Slate Sec 3 (4 Dedicated Disguised-Pattern Subsections):** Remove the redundant recap table at the top of Sec 3 and unpack into Sec 3.1–3.4:
  - **Sec 3.1:** Residue-Class Wildcard Bucketing (`i % k` + non-monotonicity of `can_do(k)`), anchoring `fig:m02_residue_buckets` cleanly inside Sec 3.1 so it never floats past Sec 3.2's heading.
  - **Sec 3.2:** Prefix-Sum Mod-$K$ Divisibility with Negatives ($K \ge 1$ precondition, blank-page inner monologue turning $K \mid (P[r] - P[l])$ into matching remainders, plus 2–3 sentences generalizing from counting `cnt[r]` to **longest subarray** `first_idx[r]`).
  - **Sec 3.3:** Finite-State Cycle Period Skipping with a local `notationbox` ($\mu, \lambda, R_L$), `fig:m02_cycle_lollipop`, and plain-English reading of $\mu + ((K - \mu) \bmod \lambda)$.
  - **Sec 3.4:** Streaming Huge Decimal Strings ("Is this 50,000-digit number divisible by 7?" + gloss "Horner's method" + childhood mod-3/mod-9 digit-sum wink + `a % p == 0` reminder) & Repunits (insert explicit "$k$ repunits into $k - 1$ nonzero buckets $\{1, \dots, k - 1\}$" Pigeonhole clause). *(Human, Naive Reader, Scholar, Programmer, Visual, E1.3)*
- **[M12] Clean-Slate Sec 4 (Story-Driven Cold-Problem Worked Examples):** Replace duplicate Examples 4.1 (`"A?B?A?B?"`) and 4.4 (`2 mod 3, 3 mod 5, 2 mod 7`) with fresh, story-driven cold-problem walkthroughs narrating blank-page inner monologue, including a **nested non-coprime power tower** (e.g., $2^{3^{100}} \bmod 12$ tracing the saturating threshold) and a fresh **non-coprime CRT / cyclic schedule** puzzle, alongside upgraded narrative traces for Binary Exp, Extended Euclid, and Repunits. *(Human, Naive Reader)*
- **[M13] Sec 5 Intros & Sec 6 De-Duplication:**
  - Add 3-line whiteboard intuition for Russian peasant multiplication (`mul_mod` fallback), motivate `Modular<Mod>` with the pain of a single missed `% M` in a DP recurrence, and add a brief note on adapting `Modular` for runtime moduli (`static inline std::int64_t mod` or Listing 1–2 helpers). *(Human, Programmer)*
  - De-duplicate Sec 6's `calloutbox` vs. Lookup Table and add a brief **"How to Spot Disguised Remainders"** coaching block. Standardize all circular-array formulas (Sec 3/6/7) to overflow-safe `safe_mod(idx + safe_mod(step, N), N)`. Note zero-padding to $k$ digits for "last $k$ digits" (`mod_pow(a, b, 10^k)`). *(Human, Programmer, Scholar)*
- **[M14] Upgrade Exercises & Fix Solution Defects:**
  - Replace Ex 7 (duplicate Euler) with a **Wildcard Periodicity non-monotonicity** or **Cycle Period Skipping ($\mu, \lambda$)** drill; replace Ex 10 (duplicate Ext. Euclid) with a **Non-Coprime CRT / Linear Congruence** drill (and fix Solution 10's mismatched `-2(-5) = +10` trap note); add a disguised Sec 3 scenario to Ex 9 (`Triage`); give bare arithmetic drills (Ex 3, Ex 5) a 1-sentence puzzle wrapper; note `001` zero-padding in Solution 9(1). *(Programmer, Human, Naive Reader, Scholar)*

### Math Precision, Typography & `SKILL.md` Hygiene
- **[M15] Typography & Page-Flow Fixes:**
  - Remove `\begingroup\small\setlength{\parskip}{1pt}` / `\endgroup` from the Practice Sheet so all 6 drills breathe at canonical `\normalsize` across 1–2 airy pages. *(Visual, E1.3)*
  - Restore canonical Page 1 Front Matter padding (`top=12pt, bottom=12pt, after skip=10pt` on Title Banner; `\vspace{2pt}{\setlength{\parskip}{1pt}\small\tableofcontents}`). *(Visual)*
  - Guard colon-ending lead-ins before boxes/tables with `\Needspace*{11\baselineskip}`–`12\baselineskip` (preventing stranded colons on pp. 4, 10 and late-page breaks before subsections), keep paragraphs to crisp 4–5 rendered lines (~60–80 words), and add 2–3 line narrative bridges between adjacent boxes. *(Visual)*
- **[M16] Mathematical Precision & Terminology Polish:**
  - Briefly state $\equiv \pmod m$ is an equivalence relation (reflexive, symmetric, transitive) and add the 1-line uniqueness proof of $a^{-1} \bmod m$; name Euclid's Lemma (`\modlink{m03}{Module~03}`) in Coprime Cancellation; tighten canonical inverse range to $[1, m - 1]$; note $b \ge 2$ / $O(\log(b + 2))$ for binary exponentiation; clarify set-builder `|` ("such that") vs. divides `|`; spell out "if and only if" (no undefined `iff`). *(Scholar, Naive Reader)*
- **[M17] Glossary, `\idxterm` & Version History:**
  - Add missing symbols ($\operatorname{rem}(a, m)$, $\mu/\lambda$, $d(N)$) and Core Concepts (Coprime Cancellation Law, Cycle Period Skipping, Horner Reduction) to Section 8 Glossary, and refine Ring ($\mathbb{Z}/m\mathbb{Z}$) to note commutative ring with unity / field when $m$ is prime. *(Visual, Scholar)*
  - Keep `10–20` Title Case singular `makeindex`-safe `\idxterm` tags (moving `\idxterm{Multiplicative Order}` to Sec 2.8).
  - Append one concise print-native `2026-12-08` row to **Version History** (leave all prior rows untouched).
  - Queue any new signals in `stage3/writer_handoff.md` for `00.problem_solving_guide.tex` (do NOT edit `00A` now).
