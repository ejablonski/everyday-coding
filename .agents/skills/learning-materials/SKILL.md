---
name: learning-materials
description: >-
  Use this skill when creating, editing, auditing, or recompiling any
  learning material file in the learning_materials/ directory. This skill
  defines every rule for voice, pedagogical depth, structure, diagrams,
  canonical LaTeX styling, compendium integration, automated verification, and
  multi-persona quality review. Always consult this skill before working with
  learning materials.
---

# Learning Materials Skill

This skill governs the creation, organization, voice, styling, verification, and maintenance of all `.tex` learning material files in `learning_materials/`.

The canonical LaTeX preamble and document skeleton live alongside this skill in `.agents/skills/learning-materials/references/canonical_preamble.tex`.

---

## Portability and Privacy Rules

- **Zero absolute or user-specific paths**: Never hardcode machine-specific, user-specific, or absolute paths (such as `C:\...`, `/home/...`, `/Users/...`, or full paths to executables) in any document, script, plan, or skill file. This repository is public and portable across platforms (Windows, Linux, macOS).
- All paths referenced in documentation or code must be repository-relative (e.g., `learning_materials/`, `.agents/skills/learning-materials/`).
- **Tooling assumptions**: Assume standard development tools (`pdflatex` and `makeindex` from TeX Live / MacTeX / MiKTeX, `pdftoppm`, `python3`, `g++`) are installed and accessible via the system `PATH`.
- If a required tool is missing, fails to run, or is not in `PATH`, the agent must **prompt the user** to install or expose the tool, or ask for suitable alternatives, rather than guessing arbitrary machine paths or failing silently.

---

## Clean Directory Policy (Human-Facing Content Only)

The `learning_materials/` directory must remain completely clean and uncluttered at all times. It is strictly reserved for human-facing learning material documents.

- **Only human-facing files (plus the verification tool) are permitted in `learning_materials/`**:
  - LaTeX monograph source documents (`XX.<topic>.tex`).
  - Compiled PDF monographs (`XX.<topic>.pdf`).
  - Core meta guides (`00.problem_solving_guide.tex`/`.pdf`, `00.cpp_reference.tex`/`.pdf`).
  - The unified master book wrapper (`complete_study_guide.tex` and `complete_study_guide.pdf`).
  - The automated verification script (`verify_learning_materials.py`).
- **Strictly forbidden in `learning_materials/`**:
  - **Build artifacts**: Any LaTeX auxiliary files (`.aux`, `.log`, `.out`, `.toc`, `.idx`, `.ilg`, `.ind`, `.synctex.gz`, `.fls`, `.fdb_latexmk`, etc.).
  - **Scratch directories**: Any `scratch/`, `tmp/`, `.cache/`, or other temporary working folders.
  - **Intermediate or generator scripts**: Python generation scripts (`generate_*.py`, `rewrite.py`, `refactor.py`), shell scripts, temporary text dumps, or scraps (only `verify_learning_materials.py` is permitted).
  - **Any file not directly intended for human reading**: Meta files, internal notes, or partial drafts.
- **Handling temporary scripts and scratch work**:
  - All scratch files, Python math-verification scripts, rendered PNGs, or helper tools must be kept in an external scratch directory outside `learning_materials/`, **never** inside `learning_materials/`.
  - If any build or intermediate file is created anywhere in or near `learning_materials/`, delete it immediately before completing the turn.

---

## File Naming and Number Prefix Convention

Every `.tex` and `.pdf` file in `learning_materials/` carries a two-digit numerical prefix (`XX.`) matching its chapter number in `00.problem_solving_guide.tex`:

- **`00.` — Core Tooling and Meta Guides**:
  - `00.problem_solving_guide.tex` / `.pdf` — Central cold-start triage guide and symptom-first signal index.
  - `00.cpp_reference.tex` / `.pdf` — Modern C++23 reference and idiom guide.
- **`01.` onwards — Topic Modules**:
  - `01.combinatorics_permutations.tex` / `.pdf`
  - `02.modular_arithmetic.tex` / `.pdf`
  - `03.number_theory.tex` / `.pdf`
  - `04.sequences_and_series.tex` / `.pdf`
  - `05.recursion_and_backtracking.tex` / `.pdf`
  - `06.dynamic_programming.tex` / `.pdf`
  - `07.graph_algorithms.tex` / `.pdf`
  - `08.binary_search.tex` / `.pdf`
  - `09.string_algorithms.tex` / `.pdf`
  - `10.greedy_algorithms.tex` / `.pdf`
  - `11.monotonic_stacks_and_queues.tex` / `.pdf`
  - `12.bit_manipulation_and_bitmasks.tex` / `.pdf`
  - `13.two_pointers_and_sliding_window.tex` / `.pdf`
  - `14.heaps_and_priority_queues.tex` / `.pdf`
  - `15.trees_and_bsts.tex` / `.pdf`
  - `16.fenwick_and_segment_trees.tex` / `.pdf`
  - `17.computational_geometry.tex` / `.pdf`
- **Unified Compendium**:
  - `complete_study_guide.tex` / `.pdf` — Single-PDF book bundling `00.`–`17.` with a Study Roadmap DAG, silent screen hyperlinks on `\modlink` and `Answer: p. XX`, and a back-of-book Alphabetical Concept Index.
- **Rules**:
  - Source `.tex` and compiled `.pdf` files must always share the exact same prefix and basename.
  - New modules take the next sequential slot in `00.problem_solving_guide.tex`, `complete_study_guide.tex`, and this list.

---

## Target Audience

Every document is written for a reader who:

- **Is a programmer first** — comfortable with modern C++, functions, loops, basic recursion, pointers/references, and standard containers (`std::vector`, `std::string`). Code analogies are intuitive and strongly encouraged.
- **Treats formal math as a blank slate** — the reader does **not** remember ~90% of school/university mathematics (algebraic identities, summation manipulations, set theory, combinatorics terms, number theory theorems, linear algebra jargon). Never assume prior familiarity with a named concept or expect the reader to mentally bridge a skipped algebra step.
- **Learns by seeing concrete tiny examples and doing by hand** — values warm plain-English explanations, small hand-listed cases ($n = 2, 3, 4$), and visual traces before general formulas.
- **Welcomes real terminology when it is actually taught** — do not hide real mathematical names (*Catalan numbers*, *Stirling numbers*, *bijection*, *monoid*, *barycentric coordinates*), and do not treat them as intimidating; simply define every term cleanly in plain English on first use and ground it in a tiny concrete example first.

---

## Pedagogical Writing Style: "Human Explaining to Another Human"

The single highest priority of prose quality is that **every chapter must read like an engaging, curious, patient human mentor sitting next to a peer at a whiteboard**—never like a dry textbook, a sterile encyclopedia, or a compressed reference cheat sheet. **There are NO page-count or subsection-count caps** (a rich 2,000-page compendium that truly enables independent problem solving is far better than a tidy 500-page summary that barely touches each topic).

1. **Engagement, Curiosity & Room to Breathe (Anti-Dryness & Anti-Summary Rule)**:
   - **Short paragraphs $\neq$ shallow explanations:** Keep individual prose paragraphs to **4–5 lines (~60–80 words)** for crisp visual rhythm—**never** as an excuse to cram a hard concept into 2–5 sentences, a dense sub-bullet, or a 1-line "Mini-check." Every core concept should take as many airy, engaging paragraphs, dedicated subsections, and concrete traces as a human genuinely needs to internalize it and apply it cold.
   - **Hook curiosity before formulas:** Open major topics with a vivid puzzle, historical or engineering mystery, or counterintuitive paradox that makes the reader *want* the answer—never a flat *"Suppose you need to compute..."* or *"Definition:"*.
   - **Teach the solver's inner monologue:** Let the reader try the obvious naive approach first, watch *viscerally* where it breaks, build a memorable physical/visual mental model, and pause to ask *"wait—why on earth did that actually work?"* before formalizing the rule.
   - **Break formulaic cadence & box-stacking:** Never march mechanically through `formula` $\to$ `Read this as` $\to$ `1-line check` $\to$ `watchoutbox` $\to$ `tryitbox` $\to$ next topic. Weave genuine human narrative threads between boxes and subsections, and **never** shrink fonts or crush spacing to save pages.
   - **Preserve the shell, freely scrap weak content (Clean-Slate Rewrite Rule):** Never bolt transitions onto fundamentally dry, stiff, or shallow legacy prose drafted by older models. Preserve the canonical visual/LaTeX shell, top-level 9-section + 3 back-matter architecture, good diagrams, and immutable Version History rows—but if a legacy section, subsection, example, or exercise is fundamentally low quality, **scrap it outright and write it fresh from a clean whiteboard.**
   - **Avoid robotic phrasing:** Replace stiff textbook lead-ins (*"Observe that..."*, *"It follows immediately..."*, *"One readily verifies..."*) with direct, active human language.

2. **The 4-Beat "Origin Story" with Semantic Lead-In Labels**:
   Use colored lead-in macros (`\painbeat`, `\ahabeat`, `\examplebeat`, and `watchoutbox` — plus inline `\breaksbeat`, `\invariantbeat{...}`, and `\whybeat` defined in `references/canonical_preamble.tex`) to give every major algorithm or technique a clear storytelling arc—**as a flexible narrative spine, not a rigid 1-sentence fill-in-the-blank form** *(use full 4-beat arcs for major algorithms/theorems; short lemmas or helper notes need only a brief inline explanation)*:
   - **The Problem** (`\painbeat`, amber): What breaks or scales poorly with the obvious brute-force idea?
   - **The "Aha!" Insight** (`\ahabeat`, teal): What structural property, symmetry, or invariant makes the shortcut possible? Give this beat whatever multi-paragraph room it genuinely needs.
   - **Mini-Example First** (`\examplebeat`, blue): Walk through a tiny 3-to-5-element numerical case *before* writing any general formula so every symbol maps to concrete numbers.
   - **When It Breaks** (`watchoutbox` for prominent boxed counterexamples, or `\breaksbeat` inline): One sharp counterexample proving why a precondition is non-negotiable.
   - **Supporting Beat Macros:** Use `\invariantbeat{<Name>}` for crisp 1-line loop invariants and `\whybeat` (in `00.cpp_reference.tex` and design notes) to motivate why a language/library feature exists.

3. **Zero Unanswered "But Why?" & Connected Math**:
   - **Explain alien terms before using them:** Define real vocabulary (*bijection*, *coprime*, *monoid*, *singleton*, *collinear*, `iff` $\to$ "if and only if", etc.) in plain English on first use in the chapter (or briefly recap if reintroduced after several sections).
   - **Eliminate cognitive dissonance:** Never make a proof move that appears to violate an earlier warning (e.g., "cancelling a factor modulo $m$" after warning "never divide modulo $m$") without explicitly bridging *why* the rule allows that specific case.
   - **Concrete hand-list before general formulas:** Start with tiny cases ($n = 2$ or $3$) using everyday objects (`Alice, Bob, Carol`, 3 coins, 5 tiny parentheses strings) so the general formula feels earned rather than pulled from thin air.
   - **Show intermediate algebra steps ("No Magic `=`"):** Whenever equating two non-obvious algebraic forms, write out the 2–3 middle high-school steps (expanding, factoring, cancelling) and sanity-check on a tiny number ($n = 3$).
   - **No "drive-by" subsections:** Never compress a concept into a 2-sentence definition + bare recurrence with no concrete example.
   - **Cross-module referencing (Home Module vs. Consumer Module):** Modules are chapters of one connected book, not isolated islands. Apply this clean split:
     - *Home Module:* Owns the full 4-beat Origin Story, proof/derivation, edge cases, diagrams, and standalone C++23 implementation.
     - *Consumer Module:* Gives a crisp 2–4 sentence plain-English recap of what the tool does + its precondition/complexity (plus a tiny numeric check if directly used) in `prereqbox` or inline on first use, and points to the Home Module via `\modlink{mXX}{Module~XX}` (e.g., *"See \modlink{m03}{Module~03} for the full derivation"*). Never duplicate another chapter's derivation.
   - **Dedicated Onboarding (`prereqbox`):** Open every topic module with a breakable `prereqbox` (*"Before You Start: Basics \& Stuff to Know"*) right after `\tableofcontents`. Keep it strictly to prerequisites (do not duplicate Section 1), and make it **as long as the topic genuinely needs**—never cap it artificially.

4. **Prose-to-Code Parity (Strict)**:
   - Never teach Algorithm A on paper in Sections 2–4 and silently implement Algorithm B in Section 5 (for example, teaching recursive back-substitution on paper while coding an unexplained iterative `std::exchange` loop, or deriving orthogonal-switch CRT on paper while coding pairwise CRT).
   - Either teach and hand-trace the exact mechanism implemented in Section 5, or include an explicit bridge trace showing step-by-step how the paper method turns into the code.

5. **The Cold-Problem Test (Real-World Problem Modeling)**:
   - Every topic module (`01`–`17`) must equip a reader to **recognize and model disguised real-world puzzles and engineering problems**, not merely recite textbook theorems.
   - Include the practical modeling patterns practitioners actually reach for (e.g., residue-class `i % k` bucketing and periodicity in Module 02, non-trivial state design in DP, invariant spotting in Greedy), while keeping all prose strictly platform-agnostic.
   - Replace trivial filler worked examples (such as *"what time is 100 hours from 3:00?"*) with worked examples that walk through the exact steps where a real solver gets stuck.

6. **De-Alienating Equations & Local Symbol Mini-Tables**:
   - Wrap key equations in `\begin{formulabox}` pairing the formula immediately with a **"Read this as:"** plain-English translation.
   - Prefer plain English words and concrete arrays like `[1, 3, 5, 8]` in prose over dense symbols like `$\forall$`, `$\not<$`, or `$\langle s_0, \dots \rangle$`.
   - Keep the complete Glossary in **Section 8**, **and** place a borderless-vertical `booktabs` `\begin{notationbox}` right at the start of any subsection introducing 2+ domain symbols.

7. **High-Leverage Pen-and-Paper Suite (`tryitbox` + Practice Sheet + Trap Diagnostics)**:
   - Combine **6–8 compact inline micro-drills** (placed right after key concepts) with a dedicated **End-of-Chapter Practice Sheet** (**5–6 mixed cold-start drills** with zero subsection hints, placed on its own fresh page right before Solutions).
   - Rotate systematically across all **6 Thinking Modes**, displayed as a colored pill in `\begin{tryitbox}{<Mode>}{<Short Title>}{<id>}`:
     1. **`Trace`** — Short 4–6 element hand-trace focused on the key invariant transition.
     2. **`Debug`** — Spot a subtle bug in a 3–6 line snippet or construct the smallest breaking counterexample.
     3. **`Twist`** — Modify an existing template for a slight requirement change (e.g., max $\to$ min, linear $\to$ circular).
     4. **`Edge Cases`** — Stress-test on classic killers (`all equal`, `strictly sorted`, `k = 1`, `empty/zero`, negatives, non-coprime).
     5. **`Triage`** — Cold-start tool selection on 2–3 disguised problem statements without giveaway keywords.
     6. **`Derive`** — Compute tiny cases ($n = 1 \dots 4$) by hand to discover a formula, recurrence, or complexity bound.
   - **Zero inline spoilers & 1-line diagnostic traps:** Place concise solutions (`\label{sol:<id>}`) in **Solutions to Pen-and-Paper Exercises**, ending every solution with a 1-line `\trapnote{...}` (**Common trap:**) diagnosing the most likely mistake.

---

## Print-First & Screen-Friendly Rule (Strict)

Preserve the existing visual identity—every learning material must work equally well **when printed on paper** and **when read on screen**:

- **Zero interactivity wording (STRICT — print-native prose only):** NEVER write reader-facing prose, captions, or headings in any `learning_materials/*.tex` file (including `complete_study_guide.tex`) that mentions, implies, or advertises digital interactivity in the study materials—no *"click here"*, *"click any module to jump"*, *"click to move to module"*, *"every card is clickable in digital PDF viewers"*, *"clickable links"*, *"tap"*, *"hover"*, *"scroll up/down"*, *"follow the link"*, *"sidebar bookmarks"*, *"Ctrl+F"*, *"jump straight to"*, or *"press Alt+Left to return"*. **Keep `\modlink{mXX}{...}`, `Answer: p.~\pageref*{sol:...}`, and Further Reading `\url{...}` macros intact** so screen hyperlinks work silently in `complete_study_guide.pdf`, while every visible word reads 100% naturally on printed paper (e.g., *"See Module 03"*, *"Turn to Module 02"*, *"Answer: p. 518"*).
  - *Carve-outs:* External web resources in Further Reading (such as Brilliant.org) may still be described accurately, and historical **Version History** entries are immutable audit logs (do not retroactively rewrite prior rows, though new Version History rows must also stay print-native).
- **No web-only navigation cues:** Never rely on web-style buttons like `[Check Answer]`. Number every exercise (`Exercise 1`, `Exercise 2`, ...) with a crisp mode pill and a quiet printed page reference (`Answer: p.~\pageref*{sol:exN}` in muted gray).
- **Compact prompts (no wasted write-in space):** Do NOT add blank dotted lines or empty fill-in grids inside exercise boxes—readers work on scratch paper.
- **Per-section page breaks:** Every major `\section` (and unnumbered back-matter sections) starts on a fresh page (`\renewcommand{\sectionbreak}{\clearpage}` placed right after `\end{prereqbox}` at the end of Front Matter) with `fancyhdr` running headers and `Page N` footers.
- **Keep short cards intact:** Callout, formula, warning, and exercise boxes must NOT split awkwardly across pages (omit `breakable` on short boxes; keep `breakable` on `prereqbox`).
- **Grayscale-safe color harmony:** Stick strictly to the unified muted semantic palette in `references/canonical_preamble.tex` (high-contrast dark text, soft `3%–14%` fills, thick left accent bars, solid vs. dashed lines).

---

## Mandatory Document Structure

Every **topic monograph (`01.`–`17.`)** follows this exact structure (**Front Matter** + **9 Numbered Core Sections** + **3 Unnumbered Back-Matter Sections**). *(The two `00.` meta guides follow their dedicated reference and triage layouts.)*

### Front Matter (Unnumbered, Opener Page)
- **Title Banner**, **"What You'll Learn" (`overviewbox`)**, `\tableofcontents`, and breakable **"Before You Start: Basics \& Stuff to Know" (`prereqbox`)** — no academic `\begin{abstract}` or "Technical Monograph" framing.

### Core Numbered Sections (Each Starting on a Fresh Page)
1. **Foundations / Core Concepts** — Start from absolute zero in increasing complexity with concrete real-world or programming analogies.
2. **Main Topics** — Sub-topics in logical order. Open subsections with a local `notationbox` when introducing 2+ symbols; use warm 4-beat Origin Stories, `formulabox`/`watchoutbox`, concrete step-by-step walkthroughs, and compact `tryitbox` drills.
3. **Key Algorithmic Patterns** — Why naive/brute-force fails $\to$ what the efficient technique is (plain English first) $\to$ practical modeling patterns (passing the Cold-Problem Test) and visual traces.
4. **Worked Examples** — 5+ distinct, high-value examples covering all core techniques (as many as the topic genuinely needs; zero trivial filler). Every step numbered and reproducible on paper, maintaining strict prose-to-code parity.
5. **C++23 Implementations** — Modern C++23 (`std::ranges`/`std::views` where clarifying, `[[nodiscard]]`, `constexpr`, `noexcept`, `std::optional` for failure/domain boundaries). No `using namespace std;`. Plain-English conceptual explanation *before* every non-trivial listing; zero UB or unguarded overflow hazards. **Every standalone Section 5 listing MUST include explicit `#include` headers** (so `verify_learning_materials.py --cpp` compiles it; intentionally buggy `Debug` `tryitbox` snippets omit `#include` so they are skipped).
6. **Problem Pattern Recognition** — Three-step decision process (What does the problem ask for? $\to$ What is the key constraint? $\to$ Is input too large for brute force?) plus a modern `booktabs` 3-column table (`Keywords in the Problem`, `Plain English Meaning`, `Tool to Use`).
7. **Summary and Complexity Reference** — Modern `booktabs` 4-column table (`Task / Operation`, `Time`, `Space`, `Use When`; use `xltabular` with `\endhead` and no outer `center` when > 15 rows). Every non-obvious complexity bound must be justified in the chapter text.
8. **Glossary** — Two unnumbered subsections: *Core Concepts* and *Mathematical Symbols*. Every symbol and domain term used in the document must be defined here.
9. **Further Reading** — Free online resources first (`cp-algorithms.com`, `projecteuler.net` with verified problem numbers, `artofproblemsolving.com/wiki`, `brilliant.org`), then annotated book recommendations with difficulty levels.

### Unnumbered Back-Matter Sections (Each on a Fresh Page, Added to TOC)
- **`\section*{Practice Sheet: Mixed Pen-and-Paper Drills}`** (required for topic modules `01.`–`17.`; optional for `00.` meta guides) — Placed immediately after Section 9 and before Solutions; 5–6 mixed cold-start `tryitbox` drills spanning all 6 modes with zero subsection hints.
- **`\section*{Solutions to Pen-and-Paper Exercises}`** (required whenever `tryitbox` is used) — Placed immediately after the Practice Sheet and before Version History; each item uses `\label{sol:<id>}` and closes with a 1-line `\trapnote{...}`.
- **`\section*{Version History}`** (required final section before `\end{document}`) — Modern `booktabs` two-column table (**Date** in ISO `YYYY-MM-DD`, **Change** in one specific line saying *what* changed, not why). Creating the file gets `Document created.`; every later source edit appends one new row at the bottom. Never edit or delete prior rows *(except removing accidental verbatim duplicate rows)*; purely cosmetic rebuilds without `.tex` edits get no row.

---

## Canonical LaTeX Styling, Preamble & Compendium Compatibility

- **Single source of truth:** Always start new modules from `.agents/skills/learning-materials/references/canonical_preamble.tex` rather than copying ad-hoc from another `.tex` file.
- **Compendium compatibility (`standalone` with `subpreambles=false`):** `learning_materials/complete_study_guide.tex` strips each included module's preamble verbatim when building the unified book. Therefore:
  - Do **not** add custom one-off preamble macros, extra `\usepackage{...}` packages, or extra `\usetikzlibrary{...}` libraries inside a module without adding them to `learning_materials/complete_study_guide.tex` as well (currently active TikZ libraries in the book: `arrows.meta,positioning,decorations.pathreplacing`).
  - **Label scoping:** `complete_study_guide.tex` auto-scopes `sol:*` labels per module, **not** `fig:*`, `tab:*`, `sec:*`, or `eq:*` labels. Always prefix non-solution labels with the module identifier (e.g., `\label{fig:m02_mod_clock}`, `\label{sec:m02_inverses}`) so labels never collide across chapters in `--book`.
  - **Cross-module links (`\modlink{<id>}{<Label>}`):** Plain text in standalone builds, silent screen jump in the book. Canonical target IDs:
    - `m00a` $\to$ `00.problem_solving_guide.tex` (e.g., `\modlink{m00a}{Module~00A}`)
    - `m00b` $\to$ `00.cpp_reference.tex` (e.g., `\modlink{m00b}{Module~00B}`)
    - `m01` .. `m17` $\to$ `01.` .. `17.` (e.g., `\modlink{m03}{Module~03}`)
  - **Concept Index hooks (`\idxterm{<Term>}`):** Non-printing macro (no-op in standalone; populates `complete_study_guide.pdf`'s Alphabetical Concept Index). Place immediately after headings or anchor paragraphs—never use it to replace visible prose. Follow the **4-Bullet `\idxterm` Taxonomy Contract**:
    1. **Casing & Form:** Title Case, singular canonical noun phrases (`\idxterm{Modular Inverse}`, not `modular inverses`).
    2. **Hierarchy:** Flat terms or max 2-level `Parent!Subentry` (`\idxterm{Binary Search!Lower Bound}`).
    3. **`makeindex` Safety:** No raw `$...$` math or bare metacharacters (`!`, `@`, `|`, `"`) unless intentionally using `sort@display` syntax.
    4. **Signal Budget:** $10\text{--}20$ high-signal concept entries per module (avoid indexing trivial words).
- **Modern `booktabs` tables (zero vertical grid lines):** Never use vertical grid lines (`|...|...|`) or cramped `\hline` borders. Use `booktabs` (`\toprule`, `\midrule`, `\bottomrule`), `\rowcolor{primaryblue!10}` headers, `\rowcolors{2}{codebg}{white}` zebra striping, and explicit wrapping column widths (`p{...}` / `X`) as shown in `references/canonical_preamble.tex`.

---

## Platform-Agnostic Rule (Strict)

**Never name or link to any specific competitive programming or interview platform** (LeetCode, HackerRank, Codeforces, AtCoder, Kattis, CSES, Exercism, TopCoder, CodeChef, SPOJ, InterviewBit, GeeksforGeeks, etc.) inside any `learning_materials/*.tex` file.

- Do NOT write "LeetCode #22", "as seen on HackerRank", or link to platform forums.
- DO refer to problems by their mathematical or algorithmic name (*"Generate Parentheses"*, *"N-Queens Problem"*, *"Static Range Sum Queries"*, *"Periodic Wildcard Pattern Alignment"*).
- Practice references should point to curated open educational resources (`cp-algorithms.com`, Project Euler with verified problem numbers, AoPS wiki, Brilliant.org).

---

## Visual Representations (Diagrams)

Include diagrams wherever visual intuition significantly accelerates comprehension (recursion/backtracking trees with explicit pruning, graph traversals, array/pointer windows, DP transitions, modular clocks/cycles, geometric constructions).

### Permitted Approaches (TeX Live Standard)
1. **TikZ** (`\usepackage{tikz}`) — Primary tool for flowcharts, graphs, arrays with pointers, grids, timelines, and annotated conceptual diagrams.
2. **`forest`** (`\usepackage{forest}`) — Primary tool for structured tree diagrams (backtracking branches, recursion trees, binary search intervals).
3. **Verbatim ASCII/Unicode** — Last resort only, for raw console traces where graphics add no value.

### Diagram Rules & Visual Styling
- **Page-wide layout (no double-scaling):** Design diagrams natively within the A4 `0.85in`-margin `\textwidth` ($\approx 16.7\text{ cm}$; keep outer container cards within `0..15.6cm` for comfortable visual padding), using explicit `text width` on multi-line nodes. **Never stack `\resizebox{\textwidth}{!}` on top of `scale=`**—fix overflowing coordinates or node widths at the source.
- **Unified, code-harmonized color palette:** Use the canonical `\tikzset` styles (`lmbox`, `lmactive`, `lmaccepted`, `lmpruned`, `lmarrow`, `lmmuted`, `lmprunedarrow`) and exact preamble colors:
  - Base backgrounds: `codebg` (`RGB{246, 248, 250}`) or crisp white.
  - Borders & structural outlines: `codeframe` (`RGB{204, 212, 220}`) or `primaryblue` (`RGB{24, 75, 140}`).
  - Primary highlights & headers: `primaryblue` (`RGB{24, 75, 140}`), `accentteal` (`RGB{15, 118, 110}`), or `codeblue` (`RGB{15, 92, 212}`).
  - Success / accepted / matched states: `codegreen` (`RGB{22, 138, 66}`).
  - Secondary annotations & indices: `codegray` (`RGB{105, 115, 125}`).
  - Warnings / subtle highlights: `accentamber` (`RGB{180, 83, 9}`).
  - Pruned / error / conflict states: Muted dark red (`red!70!black` or `accentred`) with dashed lines. **Reserve red strictly for pruned/error/conflict states**—never use ad-hoc red shades for neutral partitions or symmetry axes.
  - Avoid neon fills, bright yellow, or uncoordinated rainbows.
- **Avoid display math (`$$...$$`) or `sloped` edge transforms that collide:** Use inline math (`$...$`) or compact `array`/`aligned` inside nodes with explicit `text width`.
- **Captions & labels:** Every figure needs adjacent explanatory text, a clear `\caption{...}`, and a `\label{fig:...}` tag so automated tooling locates its page for visual inspection.
- **Iterative compilation:** Do not shy away from TikZ/`forest` due to syntax sensitivity—compile, inspect `pdflatex` logs, and iterate until clean.

---

## Master Decision Guide (`00.problem_solving_guide.tex`) & Compendium Sync

- **`learning_materials/00.problem_solving_guide.tex`** is the cold-start routing guide that takes a reader from an unfamiliar problem statement straight to exact module references (`\modlink{mXX}{...}`) via:
  1. **4-Step Cold-Start Triage Funnel**: Input-Shape Router (`fig:input_router`), follow-up Yes/No Goal Decision Ladders (`fig:goal_opt_feas`, `fig:goal_count_query`) covering all 17 modules, Input-Size Constraint Sieve, False-Friends disambiguation table, and Worked Cold-Start Walkthroughs.
  2. **Symptom-First Problem Signal Index**: Consolidated master lookup tables grouped by problem domain/symptom cluster (`Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module`) so readers never have to guess a module number first.
  3. **Module Registry**: Concise index of all available modules with `\modlink{mXX}{...}` references.
  *(Keep all visible prose strictly print-native—zero interactivity wording!)*
- **`learning_materials/complete_study_guide.tex`** wraps all standalone modules into one PDF with a TikZ Visual Study Roadmap DAG, Master TOC, collapsible sidebar bookmarks, silent screen hyperlinks on `\modlink` / `Answer: p. XX`, and a back-of-book Alphabetical Concept Index (`\idxterm`).
- **Keep the Back-of-Book Concept Index up to date after EVERY change (Mandatory):** Whenever you add, expand, or rename any algorithm, theorem, technique, data structure, problem-modeling pattern, or C++ idiom in any module, immediately add or update its `\idxterm{...}` tag(s) in that `.tex` file (and remove stale tags if a term was removed) so `complete_study_guide.pdf`'s Alphabetical Concept Index stays exhaustive and current.
- **Sync & `--book` build policy:** Whenever creating a new module, editing `00.*`, or changing any preamble/package/TikZ library, sync `00.problem_solving_guide.tex` / `complete_study_guide.tex` and verify `--book` immediately. During the multi-module editorial overhaul (`.agents/plans/learning_materials_editorial_review.md`), queue routine `00.problem_solving_guide.tex` signal additions for Phase E5.2 and run `--book` verification at every Phase boundary (plus immediately on any preamble/library change).

---

## LaTeX Build, Automated Verification & Visual Inspection Process

- **Primary verification command** (`learning_materials/verify_learning_materials.py`):
  Checks Clean Directory Policy (`--strict-dir`), UTF-8 BOMs, raw Markdown (`**`, backticks), non-ASCII punctuation, platform-agnostic rule, absolute paths, standalone C++23 compilation (`g++ -std=c++23 -fsyntax-only -Wall -Wextra` on every `lstlisting` containing `#include`), up-to-3-pass `.aux`/`.idx`-stabilized `pdflatex` + `makeindex` build, automatic auxiliary cleanup, and selective diagram/page PNG rendering:
  ```bash
  python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --strict-dir --cpp --pdf --render-diagrams <external_scratch_dir>
  ```
  To render specific edited pages, always pass `--pages` **together with** `--render-diagrams <external_scratch_dir>` (`--pages` is ignored without `--render-diagrams`):
  ```bash
  python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --strict-dir --cpp --pdf --render-diagrams <external_scratch_dir> --pages 1,2,5-7
  ```
  To rebuild the full unified compendium:
  ```bash
  python3 learning_materials/verify_learning_materials.py --all --book --strict-dir --cpp --pdf
  ```
  *(Confirm `cpp_checked` equals the number of Section 5 standalone listings, and inspect `pdflatex` output / interactivity grep for any checks not yet automated in `verify_learning_materials.py`.)*
- **Manual `pdflatex` fallback** (run **3 passes** until `.aux` stabilizes with `-interaction=nonstopmode` inside `learning_materials/`, then delete ALL forbidden build artifacts listed in Clean Directory Policy — `.aux`, `.log`, `.out`, `.toc`, `.idx`, `.ilg`, `.ind`, `.fls`, `.fdb_latexmk`, `.synctex.gz`):
  ```bash
  pdflatex -interaction=nonstopmode XX.<file>.tex
  pdflatex -interaction=nonstopmode XX.<file>.tex
  pdflatex -interaction=nonstopmode XX.<file>.tex
  ```
- **Visual PNG inspection (`pdftoppm`):** Inspect rendered PNGs for every diagram page and every newly added/heavily edited prose, table, or exercise page. Delete all temporary PNGs and scratch scripts immediately afterward.

---

## Agent Workflow

When creating or revising a learning material:

1. Read this skill (`SKILL.md`), check `.agents/scratch/` for any active `<module_id>/state.md` resume checkpoint, and check the active plans for open checkpoints:
   - `.agents/plans/learning_materials_v2_upgrades.md` (Compendium, Module 17, Triage Overhaul & Catch2 v3 practice katas roadmap)
   - `.agents/plans/learning_materials_editorial_review.md` (Stage-Gated, Session-Resumable 5-Persona Editorial Review & "Human-to-Human" Expansion plan — executes 1 stage per user prompt using fresh Stage-3A/3B specialists before Catch2 v3 practice katas)
2. For new modules, copy `.agents/skills/learning-materials/references/canonical_preamble.tex` and assign the next sequential `XX.` prefix.
3. Author or revise `learning_materials/XX.<topic>.tex` adhering to all Front Matter + Sections 1–9 + Back Matter requirements, the **"Human Explaining to Another Human"** voice & depth standard, Prose-to-Code Parity, the Cold-Problem Test, cross-module referencing (`\modlink`), strict zero-interactivity wording, updated `\idxterm{...}` index tags, 6–8 inline + 5–6 Practice Sheet `tryitbox` drills across all 6 modes, platform-agnostic rules, and diagram guidelines.
4. Append a single concise `YYYY-MM-DD` row to the document's **Version History** section.
5. Run `verify_learning_materials.py` with `--strict-dir --cpp --pdf --render-diagrams <external_scratch_dir>`, verifying **0 errors, 0 warnings, and 0 unresolved `??` references**.
6. Execute all 5 Mandatory Quality Review Passes below (including independent Python math verification, PNG visual inspection, and multi-persona review on major editorial passes).
7. Clean up all temporary PNGs, scratch scripts, and auxiliary LaTeX files. Confirm `learning_materials/` strictly passes `--strict-dir`.
8. Audit `\idxterm{...}` entries for every added/edited concept; sync (or queue, during the editorial review plan) any new patterns, signals, complexity rows, or glossary entries into `00.problem_solving_guide.tex`; append a Version History row to `00.problem_solving_guide.tex` (if edited); and run `--book` verification whenever creating a module, changing preambles/libraries, or finishing a Phase.
9. Report page counts, compile status, and verification results to the user.

---

## Mandatory Quality, Math & Multi-Persona Review Passes

After creating or revising a learning material document, run all five passes before declaring work done:

- **Pass 1 (Mathematical Accuracy & Independent Python Verification):**
  Verify every definition, theorem, precondition, algebraic step, worked example, complexity claim (and its justification), and exercise solution. Write a temporary Python script in `<external_scratch_dir>` to independently compute and verify every non-trivial numerical example, trace, and exercise answer—never eyeball arithmetic—then delete the scratch script.
- **Pass 2 (C++23 Code Quality, Prose-to-Code Parity & Automated Hygiene):**
  - Run `python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --strict-dir --cpp`.
  - Manually audit every listing for algorithmic logic, off-by-one errors, bounds safety (`n == 0`, `k == 0`, negatives, `INT64_MIN`, non-coprime inputs), integer overflow (including intermediate multiplications!), safe sentinels (`INF = max() / 2`), `[[nodiscard]]`, and C++23 idiomatic clarity.
  - Verify **Prose-to-Code Parity**: confirm every algorithm in Section 5 is either the exact algorithm taught in Sections 2–4 or has an explicit worked bridge trace.
- **Pass 3 (Diagram Logic & Fidelity):**
  Verify every TikZ/`forest` figure, cell value, coordinate, edge label, and state transition matches the text and code indexing exactly. Confirm backtracking trees explicitly mark pruned branches (`$\times$` / `lmprunedarrow`) and every figure has a caption and `\label{fig:...}`.
- **Pass 4 (Visual & Layout Image Inspection via `pdftoppm`):**
  Render diagram pages and newly added/edited pages to PNG in `<external_scratch_dir>` and inspect them visually for:
  1. Spatial collisions, overlapping labels, or clipped margins.
  2. Clean arrow routing and readable subscripts.
  3. Natural page-wide proportions (zero double-scaling).
  4. Restrained canonical color harmony (red strictly for pruned/error/conflict states).
  5. Overall book rhythm (no box fatigue, no awkward orphan headers, clean paragraph spacing, strong visual pedagogy at 100% view scale).
  Fix defects, recompile, re-inspect, and delete all temporary PNGs.
- **Pass 5 (Multi-Persona Adversarial Review & Clean-Context Specialist Authoring):**
  For any new module or editorial overhaul pass, **do not rely solely on author self-review or author inside a bloated review context**—follow the stage-gated pipeline (`Stage 1 → 2 → 3A → 3B → 4`, stopping after every stage for the user's prompt and persisting text handoffs under `.agents/scratch/<module_id>/`, deleted in Stage 4 Step 5) in `.agents/plans/learning_materials_editorial_review.md`, using fresh Stage-3A/3B authoring specialists (`cpp-engineer`, conditional `diagram-artist`, `prose-writer`, and Stage-4 `revision-writer`) alongside the independent read-only **5-Persona Stage-1 Panel** and **3-Agent Stage-4 Post-Write Review**:
  1. **The Human (Veto Guardian)** — Audits storytelling, curiosity hooks, and genuine teaching depth with **full Stage-1 (uncapped) and Stage-4 (`THIN-OR-DRY`) veto power** against dry, formulaic, or barely-touched explanations.
  2. **The Naive Reader** — Catches unexplained jargon, cognitive dissonance, skipped algebra steps, trivial filler examples, and prose-to-code mismatches.
  3. **The Scholar** — Audits mathematical rigor, hidden preconditions, complexity justifications, and completeness (including full-file Stage-4 regression & Python audit checks).
  4. **The Programmer** — Applies **The Cold-Problem Test** (disguised real-world puzzles) and hunts C++23 UB/overflow bugs and missing practical idioms.
  5. **The Visual & Skill Editor** — Preserves the canonical visual identity and verifies layout hygiene, strict zero-interactivity wording, up-to-date `\idxterm{...}` entries, and 100% `SKILL.md` compliance on rendered PNGs (**never** penalizing page/subsection count or shrinking typography to save pages).

---

*Reminder: Whenever editing an existing learning material `.tex` file, always append one concise `YYYY-MM-DD` row to its **Version History** table before recompiling.*
