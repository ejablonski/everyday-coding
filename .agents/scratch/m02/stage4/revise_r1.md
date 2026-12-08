# Stage 4 Round-1 Consolidated Revision List — `m02` (`learning_materials/02.modular_arithmetic.tex`)

- **Round 1 Verdicts:** `post-human`: **PASS** | `post-scholar`: **REVISE** (1 item) | `post-tech-visual`: **REVISE** (1 item)
- **Stage 3A Re-Run Needed:** `NO` (zero C++23 or TikZ diagram defects).

## Required Surgical Fixes (for `revision-writer`, Template S3-R)

1. **[R1-1] Factual Boundary Fix (`NEW-REGRESSION`, `post-scholar`):**
   - **Location:** Line 1514 (Example 4.5, Repunit Divisibility).
   - **Issue:** Claims that building a repunit `11111...` in `int64_t` overflows at length $19$. In fact $R_{19} = 1{,}111{,}111{,}111{,}111{,}111{,}111 \le 2^{63} - 1 = 9{,}223{,}372{,}036{,}854{,}775{,}807$, so overflow first occurs at length $20$ ($R_{20} > 2^{63} - 1$).
   - **Fix:** Change `overflows at length $19$` to `overflows at length $20$`. *(Coordinator will add `R_19 <= INT64_MAX < R_20` to Round 2's Python audit.)*

2. **[R1-2] Stranded Colon Lead-In Guards (`[M15]`, `post-tech-visual`):**
   - **Location:** Line 1066–1068 (Page 16, before Exercise 5 `tryitbox`) plus the 6 other unguarded `tryitbox` colon lead-ins at Lines 477, 548, 801, 1165, 1432, and 1594.
   - **Issue:** The colon-ending lead-in line before Exercise 5 sits stranded at the bottom of Page 16 while Exercise 5 jumps to Page 17; six other `tryitbox` colon lead-ins lack `\Needspace*` guards and risk stranding on page reflow.
   - **Fix:** Add `\Needspace*{11\baselineskip}` immediately before Line 1066 and before the other six unguarded `tryitbox` colon lead-ins (Lines 477, 548, 801, 1165, 1432, and 1594).
