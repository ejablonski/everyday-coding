# Learning Materials Editorial Review & "Human-to-Human" Expansion Plan

> **Purpose:** Master execution plan and agent handoff tracker for deep, multi-persona proofreading, pedagogical expansion, and voice refinement across every monograph in `learning_materials/`.
>
> **Roadmap Position:** Execute **after** Phase 4 (Actionable Problem-Triage Overhaul — completed `2026-12-07`) and **strictly before** Phase 5 (Catch2 v3 Katas) in `.agents/plans/learning_materials_v2_upgrades.md`.
>
> **Governing Standard:** Every rule in `.agents/skills/learning-materials/SKILL.md` remains strictly mandatory (canonical preamble in `.agents/skills/learning-materials/references/canonical_preamble.tex`, print-first design, platform-agnostic rule, Clean Directory Policy, C++23 checks, visual inspection, and Version History).

---

## Why This Phase Exists (Two Non-Negotiable Directives)

Earlier overhaul passes fixed factual bugs, built a strong visual design, and added structured boxes—yet reading chapters like `learning_materials/02.modular_arithmetic.tex` exposed a core weakness of single-agent batched editing:

1. **Preserve the Visuals and Structure:** The print-first typography, color palette, `tcolorbox` hierarchy, TikZ diagrams, and canonical structure (**Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections** for topic modules `01.`–`17.`, plus dedicated meta-guide structures for `00.*`) are already strong and **must be preserved**. Do not redesign the look and feel unless fixing a concrete layout collision or page-flow defect.
2. **Eliminate Dry, Compressed Explanations ("Human Explaining to Another Human"):** This compendium is **not** a terse reference handbook—a 2,000-page book that genuinely equips the reader to solve real programming and math problems independently is infinitely better than a tidy 500-page summary that barely touches each idea. Every concept must be given full room to breathe, opened with genuine curiosity (a vivid puzzle, mystery, or real engineering snag), built from a failed naive attempt to a sticky mental model, and explained in the warm, engaging, patient voice of **one human teaching another human at a whiteboard**, while staying broken into crisp 4–5 rendered PDF line paragraphs (~60–80 words) so the layout stays airy and pleasant to read.

---

## The 5-Persona Adversarial Review Panel

Every module is audited in **Stage 1** by **five independent, read-only reviewer subagents** launched in parallel before any edits are made. Separating blind reviewers from the Coordinator and fresh Stage-3 authoring specialists eliminates "checklist blindness", prevents context bloat during writing, and keeps responsibilities sharp and non-overlapping.

### Persona 1: The Human (`human-mentor`) — *Engagement, Curiosity, Voice & Teaching Depth (Veto Guardian)*
- **Owns:** Making the chapter genuinely interesting, gripping, and teachable—vivid puzzle/story hooks, honest failed naive attempts, sticky mental models, conversational whiteboard voice, natural narrative bridges, and hunting down EVERY dry, formulaic, or "barely touched" explanation (no cap on dryness/thinness findings).
- **Out of Scope:** Formal math preconditions/proofs (Scholar), C++ UB/overflow/Cold-Problem coverage (Programmer), page breaks/margin bleeds/`SKILL.md` lint (Visual & Skill Editor).

### Persona 2: The Naive Reader (`naive-reader`) — *Zero-Assumed-Math Programmer*
- **Owns:** Line-by-line comprehension for a capable C++ programmer who forgot ~90% of school math—unexplained jargon/symbols dropped cold, cognitive dissonance between warnings and proofs, skipped algebra steps ("magic `=`"), trivial filler worked examples, and **Prose-to-Code disconnects** (paper algorithm $\neq$ Section 5 code).
- **Out of Scope:** C++ UB/overflow/Cold-Problem coverage (Programmer), deep formal generalizations (Scholar), PDF layout/typography (Visual & Skill Editor).

### Persona 3: The Scholar (`scholar-auditor`) — *Pedantic Mathematician & Proof Auditor*
- **Owns:** Mathematical truth, hidden preconditions/domain limits ($0, 1$, negatives, non-coprime, degenerate inputs), accurate and *justified* complexity bounds, precise terminology, missing foundational sub-theorems, and emitting a `[VERIFY-IN-PYTHON]` checklist of calculations/traces/exercise answers for the Coordinator to verify programmatically in Stage 2 & Stage 4. *(Strictly read-only in Stage 1—does not execute scripts.)*
- **Out of Scope:** Conversational warmth (Human), C++23 idioms/UB (Programmer), PDF layout (Visual & Skill Editor).

### Persona 4: The Programmer (`practical-programmer`) — *Problem Solver & C++23 Engineer*
- **Owns:** **The Cold-Problem Test** (testing the chapter against 3 realistic, *disguised* puzzle archetypes, assuming the reader follows `\modlink` references for prior-module fundamentals), missing practical problem-modeling patterns/idioms, C++23 UB/overflow/bounds/warning bugs, `#include` completeness on Section 5 listings, exercise transfer quality, and flagging new patterns to queue for `00.problem_solving_guide.tex`.
- **Out of Scope:** Prose warmth (Human), pure mathematical proofs (Scholar), PDF layout/box spacing (Visual & Skill Editor).

### Persona 5: The Visual & Skill Editor (`visual-skill-editor`) — *Book Designer & `SKILL.md` Guardian*
- **Owns:** Auditing `.tex` source + capped rendered PDF PNGs (`<SCRATCH_PNG_FILES>`) for visual polish (box fatigue, awkward page breaks, orphan headings, cramped tables, margin bleeds, TikZ collisions), rendered paragraph rhythm (4–5 rendered PDF lines, ~60–80 words), canonical structure compliance, **strict zero-interactivity wording**, `\idxterm` taxonomy hygiene, Glossary completeness, and `SKILL.md` compliance. **Never** penalizes page count or subsection count, and **never** asks to shrink fonts or trim explanations to fit fewer pages.
- **Out of Scope:** Mathematical proofs (Scholar), C++ algorithmic correctness (Programmer), deep pedagogical rewrites (Human).

---

## Editorial Charter: Guardrails & Conflict Resolution

The Coordinator Agent resolves all reviewer conflicts using these 9 binding rules:

1. **Short Paragraphs $\neq$ Shallow Explanations (Anti-Compression Rule):**
   The `4–5 rendered PDF lines (~60–80 words)` paragraph cap governs *visual rhythm per paragraph*, **never** the total depth of an explanation. Hard concepts should take as many airy, engaging, conversational paragraphs, concrete traces, and full subsections as a human genuinely needs to internalize them and apply them cold.
2. **Persona Precedence Matrix:**
   - **Mathematical truth, preconditions & edge cases:** *Scholar* wins — *Human* and *Naive Reader* shape how it is taught so it stays vivid, warm, and clear.
   - **Engagement, curiosity, voice, narrative flow & depth of explanation:** *Human* wins (full veto power over dryness/thinness in Stage 1 and Stage 4) — *Visual Editor* keeps it cleanly formatted across as many pages as it naturally takes, **never** shrinking fonts or trimming prose to save pages.
   - **Jargon definitions, zero-assumed-math pacing & explicit algebra steps:** *Naive Reader* wins.
   - **Real-world problem-modeling coverage, C++23 safety & prose-to-code parity:** *Programmer* wins.
   - **Visual preservation, layout cleanliness & `SKILL.md` compliance:** *Visual & Skill Editor* wins (excluding page/subsection count, which are uncapped).
3. **Prose-to-Code Parity (Strict):**
   Never teach Algorithm A in Sections 2–4 and silently implement Algorithm B in Section 5. Either teach and trace the exact mechanism coded in Section 5, or include an explicit bridge subsection + worked trace linking paper method $\to$ code.
4. **Earned Depth & Very Soft Stage-2 Scoping (Zero Numeric Page/Subsection Caps):**
   **There are NO numeric page-growth caps and NO numeric subsection caps.** A rich, self-contained 2,000-page compendium that empowers independent problem solving is explicitly preferred over a compressed summary. Apply only a **very soft Stage-2 scoping guideline**:
   - Give every core algorithm, theorem, or problem-modeling pattern its own dedicated subsection and full intuition arc whenever it deserves one—**never** cram separate algorithms into dense sub-bullets or 2-sentence "mini-checks" to save space.
   - Include as many high-value worked examples as the chapter's techniques need (typically 5+, zero trivial filler).
   - Keep `prereqbox` strictly to prerequisites (do not duplicate Section 1); trim only genuinely empty AI padding/repetition and defer niche competition-only trivia to Further Reading.
5. **Preserve the Shell, Freely Scrap Weak Content (Clean-Slate Rewrite Rule):**
   Many modules were originally drafted months ago by older models; trying to bolt warmth onto a fundamentally dry, stiff, or shallow skeleton only produces uneven Franken-prose. Draw a sharp line between **container** and **content**:
   - **Preserve the shell:** Canonical LaTeX preamble styling, color palette, `tcolorbox` visual hierarchy, top-level structure (**Front Matter + Sections 1–9 + 3 Back-Matter Sections** for `01.`–`17.`, or dedicated meta-guide layout for `00.*`), genuinely clear TikZ/`forest` diagrams, `\modlink`/`\idxterm`/label conventions, and immutable historical **Version History** rows.
   - **Freely scrap and rewrite weak content:** Never feel obligated to salvage legacy prose, subsection boundaries, dry bullet dumps, weak worked examples, or flat exercises out of habit or diff-minimization. If a section, subsection, example, or exercise is fundamentally low quality, **discard it outright and write it fresh from a clean whiteboard.**
6. **Cross-Module Referencing (Home Module vs. Consumer Module):**
   Modules are chapters of one connected book, not isolated islands:
   - *Home Module:* Owns the full Origin Story, intuition, derivation, edge cases, diagrams, worked walkthroughs, and C++23 implementation.
   - *Consumer Module:* Gives a 2–4 sentence plain-English recap of what the tool does + its precondition/complexity (plus a tiny check if directly used) in `prereqbox` or inline, and points to the Home Module via `\modlink{mXX}{Module~XX}` (`m00a`, `m00b`, `m01`–`m17`). Never duplicate another chapter's derivation.
7. **Zero Interactivity Wording (Strict — Print-Native Prose Only):**
   Treat *any* reader-facing prose, caption, or heading in `.tex` that mentions or implies digital interactivity in the materials (*"click"*, *"clickable"*, *"tap"*, *"hover"*, *"scroll"*, *"follow the link"*, *"sidebar bookmarks"*, *"Ctrl+F"*, *"jump straight to"*, *"Alt+Left"*, etc.) as a **`[BLOCKER]`**.
   - **Preserve macros:** Keep `\modlink{mXX}{...}`, `Answer: p.~\pageref*{sol:...}`, and Further Reading `\url{...}` intact so screen links work silently while printed pages read 100% naturally.
   - **Carve-outs:** External web resources in Further Reading (e.g., Brilliant.org) may be described accurately, and historical **Version History** rows are immutable audit logs (do not rewrite prior rows, except removing accidental verbatim duplicates; new rows must stay print-native).
8. **Back-of-Book Concept Index Hygiene (`\idxterm{...}` Taxonomy):**
   Every edit must audit and update `\idxterm{...}` tags (non-printing; placed right after headings/anchor words): (1) Title Case singular canonical noun phrases (`\idxterm{Modular Inverse}`); (2) flat or max 2-level `Parent!Subentry`; (3) no raw `$...$` math or bare `makeindex` metacharacters (`!`, `@`, `|`, `"`) unless using `sort@display`; (4) $10\text{--}20$ high-signal entries per module.
9. **Compendium Label & Preamble Safety (`subpreambles=false`):**
   Never add un-synced `\usepackage`, `\usetikzlibrary` (active in book: `arrows.meta,positioning,decorations.pathreplacing`), or custom preamble macros. Always prefix non-solution labels with the module identifier (`fig:mXX_...`, `sec:mXX_...`) since `complete_study_guide.tex` auto-scopes `sol:*` only.

---

## Standardized Reviewer Output Schema & Finding Caps

Every Stage-1 reviewer subagent stays crisp and actionable to protect Coordinator context:
- **Caps (Personas 2–5):** All `[BLOCKER]`s | max **10** `[MAJOR]`s | max **4** `[EXPANSION]`s | max **5** `[MINOR]`s.
- **Persona 1 (The Human — Uncapped on Dryness/Thinness):** All `[BLOCKER]`s | **unlimited** `[MAJOR]` dryness/thinness/engagement findings | max **6** `[EXPANSION]`s | max **5** `[MINOR]`s.
- **Brevity:** Max **3 lines per finding** (exact defect + concrete direction; never write multi-paragraph replacement essays in Stage 1).

```markdown
## Reviewer Report: <Persona Name> — <Module File>

### [BLOCKER] (Bugs, Contradictions, Severe Confusion, Policy/Visual Breaks)
- **Location:** Line X–Y (or PDF Page P) | **Issue:** ... | **Fix:** ...

### [MAJOR] (Dry/Boring/Compressed Sections, Barely-Touched Topics, Prose/Code Mismatch, Missing Key Pattern, Unexplained Jargon)
- **Location:** Line X–Y | **Issue:** ... | **Fix:** ...

### [EXPANSION] (Targeted Additions That Earn Their Space)
- **Location:** Section X.Y | **Proposal:** ... | **Justification:** ...

### [MINOR] (Voice Polish, Transitions, Tightening)
- **Location:** Line X–Y | **Suggestion:** ...
```

---

## Copy-Pasteable Stage-1 Subagent Prompt Templates

Launch **five independent read-only reviewer subagents** in parallel during Stage 1. To avoid 5× redundant reads of `SKILL.md` and `00.problem_solving_guide.tex`, **only Persona 5 reads full `SKILL.md`**, and the Coordinator pastes the compact **Shared Header** below at the top of Templates 1–4 (substituting `<MODULE_PATH>`, `<MODULE_SIGNALS_EXTRACT>`, and `<SCRATCH_PNG_FILES>`).

### Shared Prompt Header (Prepend to Templates 1–4)
> **Strict Rules (Read-Only Review):** Do NOT edit any files or run write commands. Respect **Home vs. Consumer `\modlink` boundaries** (do not demand re-deriving topics owned by another module if a 2–4 sentence recap + `\modlink{mXX}{...}` is present). Keep all suggestions **platform-agnostic** (never name LeetCode/HackerRank/Codeforces/AtCoder/etc.) and **print-native** (zero "click/clickable/tap/scroll/sidebar" wording; preserve `\modlink` and `Answer: p. XX` macros). There are **no page-count or subsection-count ceilings**—never hold back a needed depth fix to save space.
>
> **Output Format & Caps:** Group findings strictly under `[BLOCKER]`, `[MAJOR]` (max 10; **unlimited** for The Human), `[EXPANSION]` (max 4; max 6 for The Human), `[MINOR]` (max 5). Max 3 lines per finding: `- **Location:** Line X–Y | **Issue/Proposal:** ... | **Fix/Justification:** ...`.

### Template 1: The Human (`human-mentor`)
> *(Prepend Shared Prompt Header)*
> You are **The Human**—an engaging, lucid, deeply empathetic human mentor (think whiteboard teaching with genuine storytelling, curiosity, and "aha!" joy) reviewing `<MODULE_PATH>`. Read the entire `<MODULE_PATH>` as a reader who wants to **actually enjoy this chapter and become able to solve cold math/programming problems on their own**—NOT read a terse reference sheet.
>
> Audit **every section** relentlessly and flag every place that feels **dry, boring, textbook-stiff, formulaic, or barely touched** (your `[MAJOR]` list is uncapped—do not hold back!):
> 1. **Dry / Reference-Sheet Openers:** Flag every topic that starts flatly (*"Suppose you need to compute..."* or *"Definition:"*) instead of hooking curiosity with a vivid puzzle, concrete mystery, real-world/historical story, or surprising twist that makes the reader *want* the answer.
> 2. **Barely-Touched / Crammed Topics (Anti-Summary Rule):** Flag every non-trivial algorithm, theorem, or modeling pattern compressed into 2–5 sentences, a single sub-bullet, or a 1-line "Mini-check" instead of earning its own dedicated subsection and full whiteboard arc (try naive approach $\to$ watch it fail vividly $\to$ build a sticky physical/visual mental model $\to$ walk through a rich concrete trace $\to$ connect to cold problem solving).
> 3. **Formulaic Cadence & Box Fatigue:** Flag stretches that march mechanically through `formula -> Read this as -> 1-line check -> Watch Out -> next topic` with zero human curiosity, wonder, humor, or *"wait—hold on, why on earth did that just work?"* pauses.
> 4. **Problem-Solver's Inner Monologue:** Flag places where we show the finished trick without narrating *how a human actually thinks of it* when staring at a blank sheet of paper.
> 5. **Scrap vs. Patch (`[CLEAN-SLATE REWRITE]`):** Whenever a legacy section, subsection, example, or exercise is fundamentally dry or structurally weak so incremental patching won't save it, explicitly mark it **`[CLEAN-SLATE REWRITE]`** so Stage 3 discards the legacy prose and writes it fresh from scratch!
>
> **Out of Scope:** Formal math edge cases (Scholar), C++ UB/Cold-Problem coverage (Programmer), PDF page breaks/margins (Visual Editor).

### Template 2: The Naive Reader (`naive-reader`)
> *(Prepend Shared Prompt Header)*
> You are **The Naive Reader**—a capable C++ programmer who forgot ~90% of formal school/university math. Read `<MODULE_PATH>` line-by-line from start to finish.
>
> Flag every single place where a real learner stops and asks *"Wait, what? Where did that come from?"*:
> 1. Unexplained mathematical jargon, symbols, or theorem names dropped before a plain-English definition + tiny concrete example.
> 2. Cognitive dissonance or apparent contradictions between sections (e.g., cancelling factors right after being told division is illegal).
> 3. Skipped algebra steps ("magic `=`") lacking 2–3 intermediate steps or a numeric check on $n = 2, 3$.
> 4. **Prose-to-Code disconnects:** Places where Sections 2–4 teach one algorithm on paper while Section 5 codes a different variant with no worked bridge.
> 5. Trivial filler worked examples that waste space instead of tracing genuinely tricky steps.
>
> **Out of Scope:** C++ UB/overflow/Cold-Problem coverage (Programmer), deep math generalizations (Scholar), PDF layout (Visual Editor).

### Template 3: The Scholar (`scholar-auditor`)
> *(Prepend Shared Prompt Header)*
> You are **The Scholar**—a pedantic mathematician and algorithms professor auditing `<MODULE_PATH>` for absolute truth, precision, and completeness. Read `<MODULE_PATH>` thoroughly.
>
> Audit and flag:
> 1. Every formula, theorem, proof sketch, worked calculation, diagram annotation, and exercise solution for factual accuracy and unstated preconditions (edge cases: $0, 1$, negatives, non-coprime, degenerate inputs, strict vs. non-strict inequalities).
> 2. Every complexity bound—verify it is both accurate and *justified* in prose.
> 3. Sloppy terminology or hand-waved generalizations.
> 4. Missing foundational sub-results that leave the chapter mathematically incomplete (respecting Home vs. Consumer `\modlink` boundaries).
> 5. **Mandatory `[VERIFY-IN-PYTHON]` Appendix:** At the end of your report, list every non-trivial numerical trace, formula identity, and exercise answer in `<MODULE_PATH>` that the Coordinator must independently verify in Python during Stage 2 & Stage 4.
>
> **Out of Scope:** Prose warmth (Human), C++23 idioms/UB (Programmer), PDF layout (Visual Editor).

### Template 4: The Programmer (`practical-programmer`)
> *(Prepend Shared Prompt Header)*
> You are **The Programmer**—a battle-tested algorithmic problem solver and modern C++23 engineer auditing `<MODULE_PATH>`. Read `<MODULE_PATH>` thoroughly. Below are the rows currently routing to this module in `learning_materials/00.problem_solving_guide.tex`:
> `<MODULE_SIGNALS_EXTRACT>`
>
> Audit and flag:
> 1. **The Cold-Problem Test:** Mentally test `<MODULE_PATH>` against 3 realistic, *disguised* puzzle archetypes belonging to this domain (assuming the reader follows `\modlink` references for prior-module fundamentals; keep all prose platform-agnostic!). Also verify every promise routed here in `<MODULE_SIGNALS_EXTRACT>` is actually taught in `<MODULE_PATH>`.
> 2. Missing high-leverage algorithmic patterns, practical idioms, or generalizations practitioners rely on.
> 3. Every C++23 listing for overflow hazards (including intermediate multiplications), signed UB (`INT64_MIN`, shifts), bounds/edge-case bugs, `using namespace std`, missing `#include` headers on Section 5 standalone listings (required for `--cpp`), inconsistent conventions across listings, and weak code explanations.
> 4. Mechanical/textbook exercises that fail to test real debugging, twisting, edge cases, or cold-start triage across all 6 modes (`Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`).
> 5. New patterns/signals that should be added to the **Pending `00.problem_solving_guide` Sync Queue**.
>
> **Out of Scope:** Prose warmth (Human), pure mathematical proofs (Scholar), PDF layout (Visual Editor).

### Template 5: The Visual & Skill Editor (`visual-skill-editor`)
> You are **The Visual & Skill Editor**—a book designer and strict `.agents/skills/learning-materials/SKILL.md` guardian. Read `.agents/skills/learning-materials/SKILL.md`, `<MODULE_PATH>`, and inspect ONLY the rendered PDF PNG files listed here: `<SCRATCH_PNG_FILES>`. Do NOT edit any files.
>
> **Output Format & Caps:** Group findings strictly under `[BLOCKER]`, `[MAJOR]` (max 10), `[EXPANSION]` (max 4), `[MINOR]` (max 5); max 3 lines per finding (`- **Location:** Line X–Y / Page P | **Issue:** ... | **Fix:** ...`).
>
> Audit and flag:
> 1. **Rendered PDF layout (`<SCRATCH_PNG_FILES>`):** Box fatigue (stacked cards without breathing room), awkward page breaks, orphan headings, half-empty pages, cramped tables, margin bleeds, TikZ/forest collisions, and 4–5 rendered PDF line (~60–80 word) paragraph rhythm.
> 2. **Strict `SKILL.md` compliance:** Canonical structure (**Front Matter + Sections 1–9 + 3 Back-Matter Sections** for topic modules `01.`–`17.`, or dedicated meta-guide layout for `00.*`), print-first rules, platform-agnostic rule, Clean Directory Policy, Glossary completeness, `\idxterm` taxonomy (Title Case singular, max 2-level, `makeindex`-safe, 10–20/module), module-prefixed non-`sol:` labels, and clean `\modlink` usage.
> 3. **Zero interactivity wording (`[BLOCKER]`):** Flag any visible prose/caption/heading mentioning *"click"*, *"clickable"*, *"tap"*, *"hover"*, *"scroll"*, *"sidebar"*, *"Ctrl+F"*, *"Alt+Left"*, or *"interactive"* **about the study materials**. *(Carve-outs: keep `\modlink`, `Answer: p. XX`, and Further Reading `\url{...}` intact; external sites like Brilliant.org in Further Reading and immutable historical Version History rows are exempt.)*
> 4. **Legacy preamble note:** Pre-existing minor preamble spacing deltas (`headheight=15pt`, `\arraystretch=1.35`) are `[MINOR]` unless causing `fancyhdr` warnings or breaking `complete_study_guide.tex` parity.
>
> **Out of Scope:** Mathematical proofs (Scholar), C++ algorithmic correctness (Programmer), deep pedagogical rewrites (Human).

---

## Copy-Pasteable Stage-3 Authoring Subagent Prompt Templates

To prevent a context-bloated Coordinator from authoring prose, code, or TikZ diagrams, **all `.tex` authoring happens inside fresh, write-enabled subagents** split into **Stage 3A (technical specialists in parallel)** followed by **Stage 3B (clean-context prose writer)**—plus a clean-context **Stage-4 Surgical Revision Writer (`S3-R`)** if Stage 4 returns `VERDICT: REVISE`.

Running **Stage 3A before Stage 3B** locks in **100% Prose-to-Code Parity** automatically (the Prose Writer writes Sections 2–4 directly against the finalized, unit-tested C++23 code) and keeps compiler/TikZ debugging noise completely out of the Prose Writer's context window.

### Template S3-A1: C++23 Engineer (`cpp-engineer`) — *Stage 3A (Skipped on `00.problem_solving_guide.tex`)*
> **Role & Clean Context:** You are the **C++23 Engineer** for `<MODULE_PATH>` (`<MODULE_ID>`). You are running in a fresh write-enabled context.
>
> **Inputs to Read:**
> 1. `.agents/skills/learning-materials/SKILL.md` (C++23 standards, `#include` rules, platform-agnostic & print-native rules).
> 2. `.agents/scratch/<MODULE_ID>/revision_brief.md` (focus on all C++23, algorithmic implementation, Cold-Problem code pattern, and UB/overflow items).
> 3. `<MODULE_PATH>` (specifically Section 5 and any inline C++ snippets referenced by the brief).
>
> **Strict Rules:**
> - **NEVER edit `learning_materials/` directly.** Write your final verified listings ONLY to `.agents/scratch/<MODULE_ID>/stage3/sec5_code.tex` and your test log to `.agents/scratch/<MODULE_ID>/stage3/cpp_test_report.md`.
> - Every Section 5 standalone `lstlisting` MUST include explicit `#include` headers (required by `verify_learning_materials.py --cpp`), zero `using namespace std`, `[[nodiscard]]` where appropriate, safe sentinels (`INF = max() / 2`), and zero signed UB / intermediate multiplication overflow.
> - **Compile AND Execute Live Runtime Unit Tests:** Copy each listing into an isolated test harness inside `<external_temp_dir>` (strictly outside the repository), compile with `g++ -std=c++23 -Wall -Wextra -Werror`, and run edge-case tests (`0`, `1`, negatives, `INT64_MIN`, max-range `int64_t` multiplications, non-coprime/degenerate inputs, empty containers, randomized stress checks against brute force where applicable).
> - Delete all temporary `.cpp` files and compiled binaries from `<external_temp_dir>` before finishing.
>
> **Outputs to Write:**
> 1. `.agents/scratch/<MODULE_ID>/stage3/sec5_code.tex` — Clean, drop-in LaTeX `lstlisting` blocks (with brief LaTeX comments noting exact function signatures, invariants, and preconditions so `prose-writer` maintains 100% Prose-to-Code Parity).
> 2. `.agents/scratch/<MODULE_ID>/stage3/cpp_test_report.md` — Concise table listing every listing name, compiler flags/warnings (`0`), runtime edge cases tested, and pass status.

### Template S3-A2: Diagram Artist (`diagram-artist`) — *Stage 3A (Conditional: Spawn Only When Brief Adds/Rebuilds TikZ or `forest` Diagrams)*
> **Role & Clean Context:** You are the **Diagram Artist** for `<MODULE_PATH>` (`<MODULE_ID>`). You are running in a fresh write-enabled context dedicated exclusively to TikZ/`forest` visual pedagogy.
>
> **Inputs to Read:**
> 1. `.agents/skills/learning-materials/SKILL.md` (TikZ/`forest` color palette, `lmprunedarrow`, label prefixing, and visual inspection rules).
> 2. `.agents/skills/learning-materials/references/canonical_preamble.tex` (to verify exact active `\usetikzlibrary` libraries and canonical colors/styles — never invent un-synced macros or libraries).
> 3. `.agents/scratch/<MODULE_ID>/revision_brief.md` (focus on all diagram creation/rebuild items).
> 4. Existing figure blocks in `<MODULE_PATH>` (to match visual conventions and avoid label collisions).
>
> **Strict Rules:**
> - **NEVER edit `learning_materials/` directly.** Write your final verified `figure` environments ONLY to `.agents/scratch/<MODULE_ID>/stage3/diagrams.tex` and your inspection notes to `.agents/scratch/<MODULE_ID>/stage3/diagram_report.md`.
> - Every figure MUST have a clear caption, a module-prefixed label (`\label{fig:<MODULE_ID>_...}`), zero double-scaling, restrained canonical colors (red strictly for pruned/error/conflict states), and zero reader-facing interactivity wording.
> - **Render & Visually Inspect Every Figure:** Build a minimal standalone `.tex` wrapper using `canonical_preamble.tex` inside `<external_temp_dir>` (strictly outside the repository), compile with `pdflatex`, render each diagram page via `pdftoppm -png -r 150`, and visually inspect every PNG for collisions, overlapping labels, clipped arrows, unreadable subscripts, and page-wide proportions. Iterate until spotless.
> - Delete all temporary `.tex`, `.pdf`, `.aux`, `.log`, and `.png` files from `<external_temp_dir>` before finishing. **NEVER** save PNGs inside `.agents/scratch/`.
>
> **Outputs to Write:**
> 1. `.agents/scratch/<MODULE_ID>/stage3/diagrams.tex` — Drop-in verified `\begin{figure}...\end{figure}` environments with placement hints in comments.
> 2. `.agents/scratch/<MODULE_ID>/stage3/diagram_report.md` — List of every figure label, visual inspection checklist result, and placement guidance for `prose-writer`.

### Template S3-B: Fresh Prose & Teaching Writer (`prose-writer`) — *Stage 3B (Runs After Stage 3A)*
> **Role & Clean Context:** You are the **Prose & Teaching Writer** rewriting `<MODULE_PATH>` (`<MODULE_ID>`). You have a 100% clean context window—your sole mission is to turn this chapter into a gripping, deeply illuminating, print-native "human explaining to another human at a whiteboard" monograph that equips the reader to solve cold problems independently.
>
> **Inputs to Read (Read ONLY These):**
> 1. `.agents/skills/learning-materials/SKILL.md`
> 2. `.agents/scratch/<MODULE_ID>/revision_brief.md` (your binding checklist of `[B#]`, `[M#]`, `[E#]` items)
> 3. `.agents/scratch/<MODULE_ID>/reviews/01_human.md` (raw voice, storytelling, and `[CLEAN-SLATE REWRITE]` feedback from The Human)
> 4. `.agents/scratch/<MODULE_ID>/stage3/sec5_code.tex` *(if present — treat as the locked, unit-tested Section 5 source of truth)*
> 5. `.agents/scratch/<MODULE_ID>/stage3/diagrams.tex` *(if present — treat as the visually verified figure source of truth)*
> 6. `<MODULE_PATH>` (current chapter source)
>
> **Strict Writing Rules:**
> 1. **Rule 5 Clean-Slate Rewrite (Scrap Weak Prose Freely):** Preserve the visual/structural shell (canonical preamble styling, `tcolorbox` hierarchy, top-level Front Matter + Sections 1–9 + 3 Back-Matter Sections, verified diagrams, `\modlink`/`\idxterm`/label conventions, and immutable historical Version History rows). Whenever a legacy section, subsection, example, or exercise is dry, stiff, or shallow (especially anything tagged `[CLEAN-SLATE REWRITE]`), **discard the old prose outright and write it fresh from a blank whiteboard.**
> 2. **Uncapped Earned Depth, Crisp Visual Rhythm:** Zero numeric page or subsection caps! Give every core algorithm, theorem, and problem-modeling pattern its own full subsection, vivid puzzle/story hook, honest failed naive attempt, sticky mental model, concrete worked trace, and cold-problem inner monologue—all broken into airy **4–5 rendered PDF line (~60–80 word) paragraphs** so every page breathes. Never shrink fonts or cram distinct algorithms into bullets to save pages.
> 3. **100% Prose-to-Code & Diagram Parity:** Integrate `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim into `<MODULE_PATH>` (do NOT silently alter tested C++23 logic or verified TikZ coordinates). Make sure Sections 2–4 teach and trace the *exact* algorithms/conventions coded in Section 5 (or provide an explicit worked bridge trace).
> 4. **Zero Interactivity, Platform-Agnostic, `\modlink` & `\idxterm` Hygiene:** Zero "click/clickable/tap/scroll/sidebar" wording in visible prose; keep `\modlink{mXX}{...}` and `Answer: p.~\pageref*{sol:...}` macros intact; respect Home vs. Consumer boundaries; prefix new non-`sol:` labels (`fig:<MODULE_ID>_...`, `sec:<MODULE_ID>_...`); audit & update `\idxterm{...}` entries (10–20 Title Case, max 2-level, `makeindex`-safe).
> 5. **Version History:** Append one concise, print-native `YYYY-MM-DD` row to the module's **Version History** table (leave all prior rows untouched unless removing a verbatim duplicate requested in the brief).
>
> **Outputs to Write:**
> 1. Updated `<MODULE_PATH>` directly.
> 2. `.agents/scratch/<MODULE_ID>/stage3/writer_handoff.md` — Concise summary mapping every `[B#]`/`[M#]`/`[E#]` ID to what was done, listing sections clean-slate rewritten, noting any newly added calculations/examples for Stage-4 Python auditing, and listing exact items to append to the **Pending `00.problem_solving_guide` Sync Queue** (do NOT edit `00.problem_solving_guide.tex` mid-phase unless Phase E5.2).

### Template S3-R: Fresh Surgical Revision Writer (`revision-writer`) — *Stage 4 REVISE Round Only*
> **Role & Clean Context:** You are the **Surgical Revision Writer** resolving Stage-4 Round-1 `VERDICT: REVISE` findings on `<MODULE_PATH>` (`<MODULE_ID>`) in a fresh write-enabled context.
>
> **Inputs to Read (Read ONLY These):**
> 1. `.agents/skills/learning-materials/SKILL.md`
> 2. `.agents/scratch/<MODULE_ID>/stage4/revise_r1.md` (the consolidated list of remaining `[B#]`/`[M#]`/`[E#]` gaps, `NEW-REGRESSION` defects, and `THIN-OR-DRY` vetoes)
> 3. `.agents/scratch/<MODULE_ID>/stage3/sec5_code.tex` and/or `diagrams.tex` *(only if re-updated by `cpp-engineer`/`diagram-artist` for this revision round)*
> 4. `<MODULE_PATH>`
>
> **Strict Rules:**
> - Fix **every** item in `stage4/revise_r1.md` thoroughly (if `post-human` flagged a `THIN-OR-DRY` section for `[CLEAN-SLATE REWRITE]`, scrap and rewrite that section completely—do not apply a shallow bandage).
> - Do **not** introduce unrelated new-topic `[EXPANSION]` scope creep.
> - Preserve all untouched verified sections, canonical formatting, zero interactivity wording, `\idxterm` hygiene, and Version History (update the current `YYYY-MM-DD` row if needed rather than adding a duplicate date row).
> - Append a short `## Round-1 Revision Notes` section to `.agents/scratch/<MODULE_ID>/stage3/writer_handoff.md` confirming every `revise_r1.md` item addressed.

---

## Copy-Pasteable Stage-4 Post-Write Review Prompt Templates

Launch **three fresh, independent, read-only Post-Write Auditors in parallel** during Stage 4 Step 4. Substitute `<MODULE_PATH>`, `<MODULE_ID>`, and `<SCRATCH_AFTER_PNG_FILES>`. Each auditor reads `.agents/scratch/<MODULE_ID>/revision_brief.md` (and `stage4/python_audit_summary.md` for Post-2) **directly from disk** rather than pasting huge blocks into the prompt. Unlike Stage 1, **Post-1 (`post-human`) and Post-2 (`post-scholar`) MUST read the entire revised `<MODULE_PATH>`** (not just `git diff`) so they can catch whole-chapter dryness, tonal whiplash, barely-touched topics, newly introduced rewrite regressions, and cross-section contradictions against untouched parts of the file.

### Shared Stage-4 Prompt Header (Prepend to Templates S4-1 through S4-3)
> **Strict Rules (Read-Only Post-Write Gate):** Do NOT edit any files or run write commands. You are verifying the finished Stage-3 rewrite of `<MODULE_PATH>` against `.agents/scratch/<MODULE_ID>/revision_brief.md`. Respect **Home vs. Consumer `\modlink` boundaries**, keep all suggestions **platform-agnostic**, and enforce **print-native prose** (zero "click/clickable/tap/scroll/sidebar" wording; preserve `\modlink` and `Answer: p. XX` macros). There are **no numeric page-count or subsection-count caps**—never flag page growth or subsection count as a defect.
>
> **Scope Contract (Catch Regressions & Thinness, Ban Unrelated Scope Creep):** Flag **all** of: (a) missed or superficially patched items from `revision_brief.md` (cite `[B#]`/`[M#]`/`[E#]`), (b) brand-new `[BLOCKER]`/`[MAJOR]` defects introduced by the Stage-3 rewrite (tag `NEW-REGRESSION`), and (c) **for `post-human` specifically**, any already-included topic that still reads dry, rushed, formulaic, or barely touched (tag `THIN-OR-DRY` as `[BLOCKER]`/`[MAJOR]`). Proposing *brand-new unrelated topics* (`[EXPANSION]` scope creep) is still disallowed in Stage 4.
>
> **Output Format:** Begin with `VERDICT: PASS` (zero remaining or newly introduced `[BLOCKER]`/`[MAJOR]` defects) or `VERDICT: REVISE`. Below the verdict, list only `[BLOCKER]` and `[MAJOR]` findings (max 3 lines each): `- **Ref:** [B#]/[M#]/[E#], NEW-REGRESSION, or THIN-OR-DRY | **Location:** Line X–Y (or Page P) | **Issue:** ... | **Fix:** ...`.

### Template S4-1: Post-Write Human Reviewer (`post-human`) — *Full-File Engagement, Depth & Comprehension (Veto Guardian)*
> *(Prepend Shared Stage-4 Prompt Header)*
> You are the **Post-Write Human Reviewer**—an engaging, lucid human mentor and discerning reader exercising **full editorial veto** over the finished chapter `<MODULE_PATH>`. Read `.agents/scratch/<MODULE_ID>/revision_brief.md` and the **entire revised `<MODULE_PATH>`** from start to finish (not just a diff).
>
> Audit and flag (return `VERDICT: REVISE` if **any** subsection fails the Coffee-Read / Whiteboard Test!):
> 1. **The Coffee-Read & Engagement Test (Veto Gate):** Read straight through as a real programmer trying to master this subject well enough to solve cold problems independently. Flag **any** subsection that still feels like a dry textbook, sterile summary, patched-over legacy draft, or mechanical `formula -> 1-line check -> Watch Out -> next` cadence—or any topic that is *barely touched* (crammed into 2–5 sentences or buried in a dense bullet) instead of earning a vivid hook, failed naive attempt, sticky mental model, and satisfying walkthrough (`THIN-OR-DRY`; call for a **`[CLEAN-SLATE REWRITE]`** when patching won't fix a weak section).
> 2. **Brief Fulfillment (Substance Over Checkboxes):** Confirm Stage 3 genuinely delivered the pedagogical depth, stories, and voice fixes required by `revision_brief.md`, rather than pasting a shallow patch just to check a box.
> 3. **Whole-Chapter Continuity & Zero-Assumed-Math Parity:** Flag tonal whiplash between newly rewritten and untouched sections, accidental repetition, unexplained newly introduced jargon/symbols, skipped algebra steps ("magic `=`"), or remaining disconnects between Sections 2–4 prose/traces and Section 5 code.
>
> **Out of Scope:** Formal math edge-case proofs (Post-Write Scholar), C++23 UB/overflow and PDF layout/PNGs (Post-Write Tech & Visual), unrelated new-topic `[EXPANSION]` requests.

### Template S4-2: Post-Write Scholar Reviewer (`post-scholar`) — *Full-File Mathematical Truth & Regressions*
> *(Prepend Shared Stage-4 Prompt Header)*
> You are the **Post-Write Scholar Reviewer**—a pedantic mathematician and algorithms professor performing final mathematical sign-off on the finished chapter `<MODULE_PATH>`. Read `.agents/scratch/<MODULE_ID>/revision_brief.md`, `.agents/scratch/<MODULE_ID>/stage4/python_audit_summary.md`, and the **entire revised `<MODULE_PATH>`** (not just a diff).
>
> Audit and flag:
> 1. **Brief Fulfillment (Mathematical Rigor):** Confirm every mathematical `[B#]`/`[M#]`/`[E#]` item in `revision_brief.md` is genuinely resolved with exact preconditions and justified bounds (not hand-waved).
> 2. **New & Modified Math Audit:** Scrutinize every newly written or edited formula, theorem, proof sketch, domain boundary ($0, 1$, negatives, non-coprime, degenerate inputs), complexity justification, diagram annotation, and exercise solution for factual errors or unstated assumptions.
> 3. **Cross-Section Consistency:** Check newly edited sections against untouched sections (Sections 1–9, Practice Sheet, Solutions, Glossary) for newly introduced contradictions, symbol/notation drift, or stale answers.
> 4. **Python Audit Completeness:** Verify `stage4/python_audit_summary.md` actually checked every non-trivial numerical example, trace, formula identity, and exercise answer in the revised chapter—especially **newly added** ones. Flag any unverified non-trivial calculation as `[VERIFY-IN-PYTHON]`.
>
> **Out of Scope:** Prose warmth/transitions (Post-Write Human), C++23 UB/overflow and PDF layout/PNGs (Post-Write Tech & Visual), unrelated new-topic `[EXPANSION]` requests.

### Template S4-3: Post-Write Tech & Visual Sign-Off (`post-tech-visual`) — *Diff, C++23, PNGs & `SKILL.md`*
> *(Prepend Shared Stage-4 Prompt Header)*
> You are the **Post-Write Tech & Visual Reviewer**—a C++23 engineer, book designer, and `.agents/skills/learning-materials/SKILL.md` guardian. Read `.agents/skills/learning-materials/SKILL.md`, `.agents/scratch/<MODULE_ID>/revision_brief.md`, `.agents/scratch/<MODULE_ID>/stage3/cpp_test_report.md` (if present), `git diff <MODULE_PATH>` (or the full revised Section 5 + changed sections if committed as WIP), and inspect ONLY the rendered after-PNG files listed here: `<SCRATCH_AFTER_PNG_FILES>`.
>
> Audit and flag:
> 1. **C++23 Safety & Technical Brief Fulfillment:** Confirm every C++23/Cold-Problem item in `revision_brief.md` is cleanly implemented, and audit all new/modified listings for overflow hazards (including intermediate multiplications), signed UB (`INT64_MIN`, shifts), bounds/edge-case bugs, `#include` completeness on Section 5 listings, and `using namespace std`.
> 2. **Rendered PDF Layout (`<SCRATCH_AFTER_PNG_FILES>`):** Inspect the after-PNGs for real layout defects: box fatigue, orphan headings/lead-in lines, cramped/clipped table cells, margin bleeds, TikZ/forest collisions, and 4–5 rendered PDF line (~60–80 word) paragraph rhythm. **STRICT:** Never flag page count or subsection count as a defect, and never suggest shrinking font sizes or trimming prose to squeeze onto fewer pages!
> 3. **`SKILL.md` Compliance & Hygiene:** Confirm zero reader-facing interactivity wording, clean `\idxterm` taxonomy, module-prefixed non-`sol:` labels, clean `\modlink` usage, and a concise print-native Version History row.
>
> **Out of Scope:** Formal mathematical proofs (Post-Write Scholar), whole-chapter voice/narrative continuity (Post-Write Human), unrelated new-topic `[EXPANSION]` requests.

---

## Stage-Gated, Session-Resumable Execution Pipeline (Strict 1 Stage per User Prompt)

### Hard Rule: Every Stage Starts From the User's Prompt (Quota & Context Protection)
A deep module overhaul invokes 5 parallel Stage-1 reviewers, Python math verification, C++23 unit testing, diagram visual iteration, clean-context full-chapter rewriting, and 3 parallel Stage-4 auditors. Running an entire module in a single uninterrupted turn risks token-quota exhaustion and context-compaction drift.

- **Mandatory Stage Stop Gate:** Execute **strictly ONE stage per user prompt**, then **STOP** and wait for the user's next prompt to launch the following stage:
  **Stage 1 $\to$ STOP $\to$ Stage 2 $\to$ STOP $\to$ Stage 3A $\to$ STOP $\to$ Stage 3B $\to$ STOP $\to$ Stage 4 (Round 1) $\to$ [if `REVISE`: STOP $\to$ Stage 4-Revise / Round 2 $\to$ STOP] $\to$ Done.**
- **Explicit Override Only:** Proceed across multiple stages in one turn **only** if the user explicitly requests it (e.g., *"run Stages 1 and 2 together"*).
- **Zero Assumptions About Prior Chat Context:** Every stage below specifies exact **Inputs Required (Resume Check)**, **Execution Steps**, **Artifacts Written**, and **Stop Gate** so that any compacted conversation or brand-new session can pick up seamlessly at any stage.

### Persistent Handoff Directory & Quick Resume Protocol (`.agents/scratch/<module_id>/`)
All inter-stage text handoffs live in `.agents/scratch/<module_id>/` (strictly **outside** `learning_materials/`, so Clean Directory Policy `--strict-dir` passes at every stage). Ephemeral binaries (PNGs, temporary `.py` scripts, temporary C++ executables) ALWAYS live in `<external_temp_dir>` (OS temp dir or agent scratch dir outside the repo) and are deleted at the end of the stage—**never** save binary PNGs or executables inside `.agents/scratch/`.

```text
.agents/scratch/<module_id>/           # e.g., .agents/scratch/m02/ (deleted completely in Stage 4 Finalize)
  state.md                             # Single source of truth for stage statuses & exact next step
  module_signals.md                    # Extracted 00.problem_solving_guide.tex rows for this module
  reviews/
    01_human.md                        # Stage 1 Persona 1 raw report
    02_naive_reader.md                 # Stage 1 Persona 2 raw report
    03_scholar.md                      # Stage 1 Persona 3 raw report (incl. [VERIFY-IN-PYTHON])
    04_programmer.md                   # Stage 1 Persona 4 raw report
    05_visual_skill.md                 # Stage 1 Persona 5 raw report
  pre_python_audit.md                  # Stage 2 pre-rewrite Python verification output
  revision_brief.md                    # Stage 2 consolidated numbered brief ([B#], [M#], [E#])
  stage3/
    sec5_code.tex                      # Stage 3A cpp-engineer verified standalone C++23 listings
    cpp_test_report.md                 # Stage 3A cpp-engineer compile + live runtime unit-test report
    diagrams.tex                       # Stage 3A diagram-artist verified TikZ/forest figures (if needed)
    diagram_report.md                  # Stage 3A diagram-artist visual inspection summary (if needed)
    writer_handoff.md                  # Stage 3B prose-writer summary + 00A sync queue items
  stage4/
    python_audit_summary.md            # Stage 4 full post-rewrite Python verification log
    r1_post_human.md                   # Stage 4 Round 1 post-human report
    r1_post_scholar.md                 # Stage 4 Round 1 post-scholar report
    r1_post_tech_visual.md             # Stage 4 Round 1 post-tech-visual report
    revise_r1.md                       # Stage 4 consolidated Round 1 REVISE action list (only if REVISE)
    r2_post_*.md                       # Stage 4 Round 2 reports (only if Round 1 returned REVISE)
```

**`state.md` Canonical Schema:**
```markdown
# Active Module State: <MODULE_ID>
- **Deliverable:** <e.g., E1.3>
- **Target File:** `learning_materials/XX.<topic>.tex`
- **Module ID:** `<mXX>`
- **Baseline Pages:** <N>
- **Diagram Work Needed:** `TBD` | `YES` | `NO` *(set in Stage 2)*
- **C++ Work Needed:** `YES` | `SKIPPED (00A)` *(set in Pre-Flight/Stage 2)*
- **Stage 1 (Blind 5-Persona Review):** `PENDING` | `DONE (YYYY-MM-DD)`
- **Stage 2 (Triage, Pre-Python & Revision Brief):** `PENDING` | `DONE (YYYY-MM-DD)`
- **Stage 3A (cpp-engineer + diagram-artist):** `PENDING` | `DONE (YYYY-MM-DD)` | `SKIPPED`
- **Stage 3B (Fresh prose-writer Rewrite):** `PENDING` | `DONE (YYYY-MM-DD)`
- **Stage 4 (Verification & 3-Agent Post-Write):** `PENDING` | `REVISE_R1` | `DONE (YYYY-MM-DD)`
- **Next Prompt to Resume:** `<exact one-line next action, e.g., "Run Stage 2 for E1.3 (m02)">`
```

**Quick Resume Protocol (Run First in Any Fresh or Compacted Session):**
1. Check `git branch` (stay on the active editorial branch, e.g., `learning/materials_updates`; create one off `master` only if currently on `master`).
2. Check if `.agents/scratch/` contains any active `<module_id>/state.md`.
   - **If found:** Read ONLY that `state.md` first, identify the first non-`DONE`/non-`SKIPPED` stage, load ONLY the files listed under that stage's **Inputs Required (Resume Check)**, and execute ONLY that single stage.
   - **If none found:** Check the **Progress Matrix** below for the next `[ ]` deliverable and start at **Stage 1**.
3. **Cross-Session / Remote-VM WIP Persistence:** Because brand-new conversations on remote VMs start from a fresh git clone, at every non-final Stop Gate commit ONLY the lightweight text handoffs under `.agents/scratch/<module_id>/` (plus modified `.tex` after Stage 3B / Stage 4-Revise — **never** binary PNGs, PDFs, or executables!) with `wip(learning-materials): <module_id> Stage X handoff` and push to the active editorial branch so a brand-new session can resume cleanly from the next stage. Stage 4 Step 5 deletes `.agents/scratch/<module_id>/` completely before the final clean module commit.

---

### Stage 1: Pre-Flight & Blind Parallel Review (5 Read-Only Subagents)
- **Inputs Required (Resume Check):**
  - Active deliverable ID & target `learning_materials/XX.<topic>.tex` from the **Progress Matrix** below.
  - `.agents/skills/learning-materials/SKILL.md` and `learning_materials/00.problem_solving_guide.tex`.
- **Execution Steps:**
  1. Confirm active non-`master` editorial branch and verify Clean Directory Policy (`python3 learning_materials/verify_learning_materials.py --strict-dir learning_materials/XX.<topic>.tex`).
  2. Extract the active module's existing signal/registry rows from `learning_materials/00.problem_solving_guide.tex` and save them to `.agents/scratch/<module_id>/module_signals.md` (passed as `<MODULE_SIGNALS_EXTRACT>` to Persona 4).
  3. Record baseline PDF page count and render **capped baseline PNGs (max 8–10 pages at 110 DPI)** into `<external_temp_dir>/before/` (all diagram pages `\label{fig:...}` + Opener/TOC p. 1 + 2–3 densest prose/box/table pages + Practice Sheet):
     ```bash
     python3 learning_materials/verify_learning_materials.py learning_materials/XX.<topic>.tex --strict-dir --pdf --render-diagrams <external_temp_dir>/before --pages <capped_page_list> --dpi 110
     ```
     Record exact generated PNG paths as `<SCRATCH_PNG_FILES>`.
  4. **Launch all 5 Stage-1 reviewers in parallel strictly blind** (Templates 1–5; do **not** inject phase pre-seeded leads like E1.3 / E5.2 into Stage 1—merge them in Stage 2).
  5. Save each reviewer's full output verbatim to `.agents/scratch/<module_id>/reviews/01_human.md` through `05_visual_skill.md`, and delete `<external_temp_dir>/before/` PNGs immediately.
- **Artifacts Written:**
  - `.agents/scratch/<module_id>/module_signals.md`
  - `.agents/scratch/<module_id>/reviews/{01_human,02_naive_reader,03_scholar,04_programmer,05_visual_skill}.md`
  - `.agents/scratch/<module_id>/state.md` (mark `Stage 1: DONE (YYYY-MM-DD)`)
- **Stop Gate:** Commit & push lightweight text handoffs (`wip(learning-materials): <module_id> Stage 1 handoff`), report a concise 5-persona findings headline count (`[BLOCKER]`/`[MAJOR]`/`[EXPANSION]` + `[CLEAN-SLATE REWRITE]` flags), and **STOP**—wait for the user's prompt to run **Stage 2**.

---

### Stage 2: Editorial Triage, Pre-Rewrite Python Audit & Persisted Revision Brief
- **Inputs Required (Resume Check):**
  - `.agents/scratch/<module_id>/state.md` (confirm `Stage 1: DONE`)
  - `.agents/scratch/<module_id>/reviews/01_human.md` through `05_visual_skill.md`
  - Any pre-seeded phase leads for this deliverable in the **Phased Rollout Schedule** below (e.g., E1.3 or E5.2)
  - `learning_materials/XX.<topic>.tex` (read selectively as needed to verify line numbers / pre-existing math)
- **Execution Steps:**
  1. Deduplicate all 5 review reports, merge any pre-seeded phase leads, and apply the **Editorial Charter & Precedence Matrix**:
     - Every `[BLOCKER]` and `[MAJOR]` (including every dryness/thinness and `[CLEAN-SLATE REWRITE]` finding from The Human) must be accepted (or explicitly rebutted with proof if factually mistaken).
     - Accept `[EXPANSION]` proposals under Rule 4's **very soft Stage-2 scoping guideline** (zero numeric page/subsection caps—accept everything closing a real comprehension, problem-solving, or mathematical gap; defer only off-topic competition trivia to Further Reading).
  2. **Pre-Rewrite Python Verification:** Run a temporary Python script in `<external_temp_dir>` verifying Scholar's `[VERIFY-IN-PYTHON]` checklist on existing examples/exercises so pre-existing math bugs are caught *before* Stage 3. Save concise pass/fail output to `.agents/scratch/<module_id>/pre_python_audit.md` and delete the temp script.
  3. **Persist the Revision Brief:** Write `.agents/scratch/<module_id>/revision_brief.md` with numbered IDs (`[B1]`, `[B2]`, `[M1]`, ..., `[E1]`, ...), explicitly organized into:
     - **Clean-Slate Rewrite Scope** (which sections/subsections/examples/exercises Stage 3B should scrap and rewrite fresh per Rule 5)
     - **Stage 3A — C++23 Worklist** (for `cpp-engineer`; or `SKIPPED` for `00A`)
     - **Stage 3A — Diagram Worklist** (for `diagram-artist`; explicitly state `Diagram Work Needed: YES` or `NO`)
     - **Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist** (for `prose-writer`)
- **Artifacts Written:**
  - `.agents/scratch/<module_id>/pre_python_audit.md`
  - `.agents/scratch/<module_id>/revision_brief.md`
  - `.agents/scratch/<module_id>/state.md` (mark `Stage 2: DONE (YYYY-MM-DD)`, set `Diagram Work Needed: YES|NO` and `C++ Work Needed: YES|SKIPPED`)
- **Stop Gate:** Commit & push text handoffs (`wip(learning-materials): <module_id> Stage 2 handoff`), summarize key brief decisions (clean-slate sections, whether `cpp-engineer` and/or `diagram-artist` will run in Stage 3A), and **STOP**—wait for the user's prompt to run **Stage 3A** (or **Stage 3B** directly if both Stage-3A specialists are `SKIPPED`).

---

### Stage 3A: Technical Specialists (`cpp-engineer` + Conditional `diagram-artist`)
*(If `state.md` marks BOTH `C++ Work Needed: SKIPPED` and `Diagram Work Needed: NO`, skip Stage 3A cleanly and proceed to Stage 3B.)*
- **Inputs Required (Resume Check):**
  - `.agents/scratch/<module_id>/state.md` (confirm `Stage 2: DONE`, check `C++ Work Needed` and `Diagram Work Needed`)
  - `.agents/scratch/<module_id>/revision_brief.md`
  - `learning_materials/XX.<topic>.tex` + `.agents/skills/learning-materials/SKILL.md` (+ `canonical_preamble.tex` if `diagram-artist` runs)
- **Execution Steps:**
  1. Launch the needed Stage-3A specialist subagent(s) **in parallel** using fresh write-enabled contexts:
     - **`cpp-engineer` (Template S3-A1):** Runs on all modules except `00.problem_solving_guide.tex`. Produces `.agents/scratch/<module_id>/stage3/sec5_code.tex` + `cpp_test_report.md` after compiling with `g++ -std=c++23 -Wall -Wextra -Werror` and passing live runtime edge-case unit tests in `<external_temp_dir>`.
     - **`diagram-artist` (Template S3-A2 — conditional):** Spawned ONLY when `Diagram Work Needed: YES`. Produces `.agents/scratch/<module_id>/stage3/diagrams.tex` + `diagram_report.md` after building, rendering, and visually inspecting every figure PNG in `<external_temp_dir>`.
  2. Verify neither specialist touched `learning_materials/` (`git status -- learning_materials/` is clean) and confirm `<external_temp_dir>` artifacts were deleted (zero PNGs or binaries inside `.agents/scratch/`).
- **Artifacts Written:**
  - `.agents/scratch/<module_id>/stage3/sec5_code.tex` & `cpp_test_report.md` *(when `cpp-engineer` ran)*
  - `.agents/scratch/<module_id>/stage3/diagrams.tex` & `diagram_report.md` *(when `diagram-artist` ran)*
  - `.agents/scratch/<module_id>/state.md` (mark `Stage 3A: DONE (YYYY-MM-DD)`)
- **Stop Gate:** Commit & push text handoffs (`wip(learning-materials): <module_id> Stage 3A handoff`), report C++23 compile/unit-test summary and diagram visual verification summary, and **STOP**—wait for the user's prompt to run **Stage 3B**.

---

### Stage 3B: Fresh Prose & Teaching Rewrite (`prose-writer`)
- **Inputs Required (Resume Check):**
  - `.agents/scratch/<module_id>/state.md` (confirm `Stage 3A: DONE` or `SKIPPED`)
  - `.agents/scratch/<module_id>/revision_brief.md`
  - `.agents/scratch/<module_id>/reviews/01_human.md`
  - `.agents/scratch/<module_id>/stage3/sec5_code.tex` *(if present)* and `.agents/scratch/<module_id>/stage3/diagrams.tex` *(if present)*
  - `learning_materials/XX.<topic>.tex` + `.agents/skills/learning-materials/SKILL.md`
- **Execution Steps:**
  1. Launch a single fresh, write-enabled **`prose-writer` subagent (Template S3-B)** pointing it strictly to the Inputs Required above so it starts with a 100% clean context window.
  2. `prose-writer` rewrites `learning_materials/XX.<topic>.tex` (applying Rule 5 Clean-Slate Rewrite freely, embedding `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code Parity, auditing `\idxterm{...}`, preserving `\modlink`/zero interactivity, appending one print-native `YYYY-MM-DD` Version History row) and writes `.agents/scratch/<module_id>/stage3/writer_handoff.md`.
  3. **Queue `00.problem_solving_guide.tex` Syncs (Phases E1–E4):** Coordinator copies any new signal/pattern/complexity rows listed in `stage3/writer_handoff.md` into the **Pending `00.problem_solving_guide` Sync Queue** at the bottom of this plan (applied cleanly in **Phase E5.2**; if an urgent `00.problem_solving_guide.tex` edit is ever made mid-phase, Stage 4 Step 1 MUST also compile and visually verify `00.problem_solving_guide.tex`).
- **Artifacts Written:**
  - Rewritten `learning_materials/XX.<topic>.tex`
  - `.agents/scratch/<module_id>/stage3/writer_handoff.md`
  - Updated **Pending `00.problem_solving_guide` Sync Queue** in this plan (if new rows were emitted)
  - `.agents/scratch/<module_id>/state.md` (mark `Stage 3B: DONE (YYYY-MM-DD)`)
- **Stop Gate:** Commit & push text handoffs + rewritten `.tex` (`wip(learning-materials): <module_id> Stage 3B rewrite`), report concise rewrite summary (clean-slate sections, queued `00A` signals), and **STOP**—wait for the user's prompt to run **Stage 4**.

---

### Stage 4: Hard Verification, Full Python Math Audit, 3-Agent Post-Write Sign-Off & Cleanup
- **Inputs Required (Resume Check):**
  - `.agents/scratch/<module_id>/state.md` (confirm `Stage 3B: DONE` or `Stage 4: REVISE_R1`)
  - `learning_materials/XX.<topic>.tex`, `.agents/scratch/<module_id>/revision_brief.md`, `.agents/scratch/<module_id>/stage3/writer_handoff.md`, and `.agents/scratch/<module_id>/stage3/cpp_test_report.md` *(if present)*
  - `.agents/skills/learning-materials/SKILL.md`
- **Execution Steps:**
  1. **Automated Hygiene, C++23, Build & Interactivity Gate:**
     - Render max 8–10 changed/diagram pages into `<external_temp_dir>/after/` (separate from any earlier folder):
       ```bash
       python3 learning_materials/verify_learning_materials.py learning_materials/XX.<topic>.tex --strict-dir --cpp --pdf --render-diagrams <external_temp_dir>/after --pages <capped_after_pages> --dpi 110
       ```
     - Confirm **0 errors, 0 warnings, 0 unresolved `??`**, and verify `cpp_checked` equals the exact count of Section 5 standalone listings.
     - Run deterministic interactivity grep on `learning_materials/XX.<topic>.tex`:
       ```bash
       grep -inE '\b(click|clickable|tap|hover|scroll|sidebar|ctrl\+f|alt\+left|interactive)\b' learning_materials/XX.<topic>.tex
       ```
       Confirm **0 hits** outside Further Reading external-site descriptions and immutable historical Version History rows.
  2. **Full Independent Python Math Audit:** Run a temporary Python script in `<external_temp_dir>` independently verifying **every** numerical example, trace, formula sanity check, and exercise solution in the revised chapter (both existing and newly added). Write the concise verification log to `.agents/scratch/<module_id>/stage4/python_audit_summary.md` and delete the temp script.
  3. **Phase-Boundary `--book` Gate:** Run `python3 learning_materials/verify_learning_materials.py --book --strict-dir` at the end of every Phase (**E1.1, E1.3, E2.5, E3.6, E4.5, E5.3, E6.2**) AND immediately whenever any preamble package/TikZ library or `00.*` file was modified.
  4. **3-Agent Post-Write Review & Sign-Off (Hard Cap: Max 2 Rounds):**
     Launch **3 fresh read-only Post-Write Auditors in parallel** using **Templates S4-1 through S4-3** above (`post-human`, `post-scholar`, `post-tech-visual`), passing explicit `<external_temp_dir>/after/` PNG paths (batched $\le 6$ PNGs if needed) to `post-tech-visual`. Save their raw reports to `.agents/scratch/<module_id>/stage4/r1_post_{human,scholar,tech_visual}.md` (or `r2_*` in Round 2), then delete `<external_temp_dir>/after/` PNGs immediately.
     - **Strict Post-Write Contract:** All three must return `VERDICT: PASS` (zero remaining `[B#]`/`[M#]`/`[E#]` gaps, zero `NEW-REGRESSION` defects, and zero `THIN-OR-DRY` vetoes). **Adding unrelated new topics (`[EXPANSION]` scope creep) is banned in Stage 4, while deepening any thin/dry already-included topic flagged by `post-human` is mandatory.**
     - **If Round 1 returns `VERDICT: REVISE`:** Consolidate all required fixes into `.agents/scratch/<module_id>/stage4/revise_r1.md`, update `state.md` to `Stage 4: REVISE_R1`, commit & push text handoffs (`wip(learning-materials): <module_id> Stage 4 R1 revise list`), report findings to the user, and **STOP** to respect quota protection. On the user's next prompt (**Stage 4-Revise / Round 2**):
       - If `revise_r1.md` flags a C++23 or TikZ diagram defect, re-run `cpp-engineer` and/or `diagram-artist` first.
       - Launch a fresh **`revision-writer` subagent (Template S3-R)** to apply `stage4/revise_r1.md` cleanly to `learning_materials/XX.<topic>.tex`.
       - Re-run Stage 4 Steps 1–4 (refreshing `stage4/python_audit_summary.md` and after-PNGs) for **Round 2**. After max 2 Post-Write rounds, resolve any remaining non-blocker taste disagreement via the Precedence Matrix with a 1-line rationale (or escalate unresolved blockers / unresolved `post-human` dryness vetoes to the user).
  5. **Final Cleanup, Dual-Tracker Update & Clean Commit (Only After `PASS`):**
     - Delete **both** `<external_temp_dir>` AND `.agents/scratch/<module_id>/` completely (confirm zero scratch files remain in the repo).
     - Re-run `python3 learning_materials/verify_learning_materials.py learning_materials/XX.<topic>.tex --strict-dir` to confirm Clean Directory Policy.
     - Check off **both** the `- [x]` checkbox in the Phased Rollout Schedule AND the `DONE (YYYY-MM-DD)` row in the Progress Matrix below.
     - Commit & push cleanly on the active editorial branch, report final page count / compile / verification summary, and **STOP** before starting the next module.

---

## Special Module Adaptation Rules (Phases E5 & E6)

The two `00.` meta guides (`00A`, `00B`) and `complete_study_guide.tex` do **not** follow the `01.`–`17.` 9-section topic skeleton, and `00.data_structures.tex` (`00C`) is a **greenfield** topic monograph—adapt Stage-1–4 templates explicitly:

- **`00.cpp_reference.tex` (E5.1):**
  - Exempt from the 9-section topic skeleton, 6-mode/11–14 drill quota, Practice Sheet, Glossary, and Further Reading (`00B` uses an 8-section reference layout, `\whybeat`, and inline drills + Solutions).
  - Reframe **Scholar** on C++23 standard accuracy/complexity/UB claims and **Programmer** on real-world STL/idiom coverage.
  - Add `\providecommand{\modlink}[2]{#2}` to `00.cpp_reference.tex`'s preamble before converting plain `Module~XX` mentions to `\modlink{mXX}{...}`, and remove the accidental verbatim duplicate `2026-11-29` Version History row (`L1087–1088`).
- **`00.problem_solving_guide.tex` (E5.2):**
  - Exempt from the 9-section topic skeleton, `--cpp` (0 C++ listings — mark `C++ Work Needed: SKIPPED (00A)` in `state.md` and skip `cpp-engineer` in Stage 3A), Prose-to-Code Parity, and 6-mode inline drill quota (`00A` uses the 4-Step Triage Funnel, 7-cluster Symptom-First Signal Index, Module Registry, Complexity Reference, Glossary, Further Reading, and Triage Practice Drills).
  - Reframe **Scholar + Programmer** to stress-test the triage funnel end-to-end on **5 disguised cold problems** across different modules, verify all 17 modules remain reachable, and drain the entire **Pending `00.problem_solving_guide` Sync Queue** below.
  - **Pre-seeded `[BLOCKER]` (withheld in Stage 1, merged in Stage 2):** Scrub all 8 reader-facing interactivity wording lines (`L220, L256, L284, L357, L364, L443, L652, L949`) to print-native prose while keeping silent `\modlink{mXX}{...}` macros intact. *(Leave historical Version History rows `L1102, L1105` immutable per Charter Rule 7.)*
- **`complete_study_guide.tex` (E5.3):**
  - Recount total verified C++23 listings (`verify_learning_materials.py --all --cpp`) and update the hardcoded count on `L379`; update `17 Self-Contained Algorithmic Monographs` (`L378`) $\to$ `17 Connected Algorithmic Monographs`.
  - Verify all 3 interactivity lines (`L383, L396, L611`, including `"collapsible PDF sidebar bookmarks"` / `"clickable"`) are 100% print-native.
  - Render only targeted sample pages (`--pages 1,2,3,4,...` covering Cover, Study Roadmap, Master TOC, spot-checked openers, and Alphabetical Concept Index) — never render all 350+ pages!
- **`00.data_structures.tex` (`00C` / `m00c`, Phase E6.1 — Greenfield Topic Monograph):**
  - **Full topic monograph structure:** Despite carrying the `00.` foundational prefix (`m00c`), `00.data_structures.tex` follows the **full Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections** skeleton starting verbatim from `.agents/skills/learning-materials/references/canonical_preamble.tex`, with `m00c_`-prefixed non-`sol:` labels (`\label{fig:m00c_...}`, `\label{sec:m00c_...}`), full 6-mode `tryitbox` + Practice Sheet suite, and `YYYY-MM-DD | Document created.` as its initial Version History row.
  - **Greenfield Stage-Gated Mapping (still strictly 1 Stage / User Prompt, persisted in `.agents/scratch/m00c/`):**
    - *Stage 1 (Architecture & Scope Blueprint — replaces Blind Review of legacy `.tex`):* Draft `.agents/scratch/m00c/blueprint.md` defining the section outline, Home vs. Consumer boundaries (never duplicating derivations owned by `00B`, `07`, `09`, `11`, `13`, `14`–`16`), TikZ diagram list, Section 5 C++23 listing list, worked examples, 6-mode drill lineup, and `\idxterm` taxonomy; run a lightweight read-only design sanity check (Human + Programmer + Scholar) on the blueprint to catch gaps early before authoring.
    - *Stage 2 (Blueprint Lock-In, Python Trace Prototyping & Authoring Brief):* Prototype every worked example, pointer rewiring trace, amortized-analysis calculation, and exercise answer in Python, then lock `.agents/scratch/m00c/revision_brief.md` with `C++ Work Needed: YES` and `Diagram Work Needed: YES`.
    - *Stage 3A (`cpp-engineer` + `diagram-artist`):* Author and compile-verify (plus unit-test with ASan/UBSan on edge cases like empty lists, 1-node lists, cycles, hash collisions, capacity-1 LRU cache) all Section 5 C++23 listings (`stage3/sec5_code.tex`) and all TikZ memory/pointer/bucket diagrams (`stage3/diagrams.tex`).
    - *Stage 3B (`prose-writer`):* Author `learning_materials/00.data_structures.tex` fresh from `canonical_preamble.tex` under the calibrated "Human-to-Human" rubric, embedding `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code Parity.
    - *Stage 4 (Hard Verification, Full Python Audit, 3-Agent Post-Write Sign-Off & Cleanup):* Identical to standard Stage 4 (`verify_learning_materials.py`, interactivity grep, full Python audit, 3-Agent Post-Write Review with `post-human` veto gate, max 2 rounds, cleanup).

---

## Phased Rollout Schedule

### Phase E0: Skill & Tooling Alignment (Before Pilot)
- [x] **E0.1 Align `.agents/skills/learning-materials/SKILL.md` with This Plan:** *(Completed 2026-12-07)*
  - [x] Clarified 4–5 rendered PDF line (~60–80 word) rhythm vs. explanation depth, codified "Human Explaining to Another Human", Prose-to-Code Parity, Cold-Problem Test, Home vs. Consumer `\modlink`, Zero-Interactivity Wording, `\idxterm` Taxonomy, label scoping, and 5-Persona Review.
  - [x] Extracted `pdflatex`-verified canonical template to `.agents/skills/learning-materials/references/canonical_preamble.tex` (synced with `complete_study_guide.tex`).
- [x] **E0.2 Pre-Pilot Tooling & Compendium Parity Patch (10–15 min before E1.1):** *(Completed 2026-12-07)*
  - [x] Hardened `learning_materials/verify_learning_materials.py`: (a) replaced hardcoded `/tmp/lm_preview` docstring (L7) with `<external_scratch_dir>` and updated `--pdf` help text; (b) errored cleanly if `--pages` is passed without `--render-diagrams`; (c) added `--dpi` option (default `110`); (d) added deterministic lint checks for reader-facing interactivity wording (exempting Further Reading external descriptions & Version History), `pdflatex` warnings (`multiply-defined`, `Label(s) may have changed`, `fancyhdr` headheight), brace-balanced `\idxterm` syntax/case collisions (supporting `sort@display` and escaped accents), `\usepackage`/`\usetikzlibrary` parity with `complete_study_guide.tex`, and duplicate non-`sol:` labels across modules; (e) replaced `tryitbox` regex with brace-balanced extraction.
  - [x] Synced `learning_materials/complete_study_guide.tex`: added missing `ostream` to `\lstset`, fixed stale comment `18` $\to$ `19`, updated `17 Connected Algorithmic Monographs`, scrubbed interactivity wording on `L383`, `L396`, and `L611`, rebuilt `complete_study_guide.pdf` (652 pages, 0 errors), and visually verified Cover, Study Roadmap, and Index opener PNGs.

### Phase E1: Gold-Standard Pilot — `02.modular_arithmetic.tex` (HARD STOP for User Review)
- [x] **E1.1 Run Full 5-Persona Review & Expansion on `learning_materials/02.modular_arithmetic.tex`:** *(Completed 2026-12-07 — 31 → 41 pages, 0 errors, 0 warnings, `cpp_checked=5`, 3-Agent Post-Write Sign-Off passed)*
  - Run Stage 1 strictly **blind**, then merge these pre-seeded leads in **Stage 2 Triage**:
    - *Human / Warmth:* Replace dry compressed blurbs with conversational whiteboard walkthroughs and smooth narrative transitions between sections and boxes.
    - *Naive Reader:* Resolve the Fermat "cancel $4!$" vs. "never divide under modulo" contradiction + prove intuitively why coprime multiplication shuffles $\{1, \dots, p-1\}$ without collisions; clarify *Lagrange's Theorem*, *multiplicative order*, *orthogonal idempotents*, and check `$\mathbb{F}_2$` gloss (`L853`); replace trivial Worked Example 1 (*"100 hours from 3:00"*) with a high-value trace; bridge paper back-substitution $\to$ iterative `ext_gcd` table and orthogonal-switch CRT $\to$ pairwise `solve_crt`.
    - *Programmer / Cold-Problem Test (Hard Acceptance Gate — closes live `00A` routing promise!):* Add practical problem-modeling coverage for **residue-class partitioning (`i % k` bucketing & modular periodicity / wildcard invariants)**, **non-coprime CRT**, **linear congruences $ax \equiv b \pmod m$**, and **$O(N)$ batch modular inverses**; fix `solve_crt` multiplication overflow hazard (`diff * (*inv)`, `L1066`) and `ext_gcd(INT64_MIN)` UB (`L1031`); align `Modular::inv()` (`L1118`) with `ext_gcd`.
    - *Scholar:* Give clear intuition for Generalized Euler's Theorem ($B \ge \phi(n)$ pre-period tail, `L822`) and justify CRT's $O(k + \log N)$ complexity ($\sum \log m_i = \log N$); Python-verify every formula, trace, and exercise.
    - *Visual & Skill Editor:* Preserve canonical visual style, bump `headheight=22pt` (`L10`), align `overviewbox` padding (`L151`), remove verbatim duplicate `2026-11-29` Version History row (`L1494–1495`), audit `\idxterm` tags, verify `--book` at Phase E1 boundary, and queue any new signals in the Sync Queue below.
  - **Commit Boundary:** Complete Stage 4 Step 5 (commit E1.1 cleanly, check off E1.1, leave E1.2 `[ ]`), report before/after summary + page count, and **HARD STOP the session** before E2.1.
- [x] **E1.2 HARD STOP — User PDF Review & Rubric Calibration:** *(Completed 2026-12-07)*
  - User inspected `02.modular_arithmetic.pdf` and confirmed **all of Module 02 still felt dry and thin**—the `+35%` page cap, `<= 3 subsections` cap, and restricted Stage-4 Human reviewer pushed the rewrite into compressed reference-sheet mode instead of deeply engaging teaching.
  - Calibrated `.agents/plans/learning_materials_editorial_review.md` and `.agents/skills/learning-materials/SKILL.md`: deleted all numeric page/subsection caps, replaced Rule 4 with a very soft Stage-2 scoping guideline, explicitly aligned the mission toward an uncapped deep problem-solving compendium (even 2,000+ pages if earned), lifted Stage-1 dryness caps for The Human, and gave `post-human` full Stage-4 veto power (`THIN-OR-DRY`) while forbidding `post-tech-visual` from shrinking fonts or penalizing page count.
- [x] **E1.3 Deep Re-Elevation Pass on `learning_materials/02.modular_arithmetic.tex` Under Calibrated Rubric:** *(Completed 2026-12-08 — 41 → 50 pages, 0 errors, 0 warnings, `cpp_checked=5`, 17/17 Python math suites, 2 new TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
  - Start at **Stage 1** of the **Stage-Gated, Session-Resumable Execution Pipeline** above (stopping after each stage — `Stage 1 → 2 → 3A → 3B → 4` — for the user's prompt) with **zero numeric page/subsection ceilings**, **Rule 5's Clean-Slate Rewrite permission**, fresh **Stage-3A/3B authoring specialists**, and the empowered **Human Reviewer** (Stage-1 uncapped dryness/engagement audit + Stage-4 `post-human` Coffee-Read / Whiteboard Veto Gate).
  - Pre-seeded leads (merge in Stage 2 after blind Stage 1):
    - *Do NOT patch around dry legacy prose (Clean-Slate Rewrite):* The user confirmed **all of Module 02 felt dry**. Treat the entire narrative prose of Sections 1–4 as fair game to scrap and rewrite cleanly from a blank whiteboard—preserving the canonical LaTeX visual shell, good diagrams (`fig:m02_mod_clock`, `fig:m02_bin_exp`, `fig:m02_crt_clocks`, `fig:m02_residue_buckets`), verified C++23 logic, and immutable historical Version History rows.
    - *All sections need genuine storytelling, curiosity, and breathing room:* Replace flat reference-sheet openers (*"Suppose you need..."*) with vivid puzzles/mysteries (e.g., Sunzi's ancient soldiers-in-formation puzzle for CRT, a live mistyped/transposed ISBN-10 detective trace in Sec 2.6, a visceral "poisoned shared factor" walkthrough showing why non-coprime powers can never return to $1$ in Generalized Euler, a concrete "why one crate beats $N$ individual shipments" intuition for Montgomery's Trick).
    - *Unpack every crammed / barely-touched topic into its own full whiteboard subsection:* Lift General Linear Congruences ($ax \equiv b \pmod m$), $O(N)$ Batch & Montgomery Inverses, Residue-Class Wildcard Bucketing (`i % k`), Prefix-Sum Mod-$K$ Divisibility with Negatives, and Finite-State Cycle Period Skipping out of dense bullets/mini-checks into full, illuminating lessons with failed naive attempts, visual mental models, and cold-problem thinking monologues ("how do you spot this from a blank page?").
    - *Restore generous typography:* Undo the cramped `\footnotesize` / `\small` squeeze on Section 2.6's checksum table and the Practice Sheet (let Practice Sheet breathe across 2 airy pages if natural rather than shrinking text).
  - **Commit Boundary:** Complete Stage 4 Step 5 (including `--book` check, full 3-Agent Post-Write Review passing `post-human`'s veto gate, and deleting `.agents/scratch/m02/`), commit E1.3 cleanly, check off E1.3, leave E1.4 `[ ]`, and **HARD STOP** before Phase E2.
- [x] **E1.4 HARD STOP — User Pilot Sign-Off Before Phase E2:** *(Completed 2026-12-08)*
  - User reviewed the re-elevated `02.modular_arithmetic.pdf` (50 pages) and approved Module 02 in its current state as the gold-standard style for Phase E2+.

### Phase E2: High-Density Math & Core Algorithmic Foundations (Stage-Gated: 1 Stage / User Prompt)
- [x] **E2.1** `learning_materials/01.combinatorics_permutations.tex` *(Completed 2026-12-11 — 39 → 57 pages, 0 errors, 0 warnings, `cpp_checked=8`, 37/37 Python math suites, 2 new TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E2.2** `learning_materials/03.number_theory.tex` *(Completed 2026-12-11 — 36 → 49 pages, 0 errors, 0 warnings, `cpp_checked=9`, 16/16 Python math suites, 2 new TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E2.3** `learning_materials/04.sequences_and_series.tex` *(Completed 2026-12-13 — 34 → 54 pages, 0 errors, 0 warnings, `cpp_checked=5`, 50/50 Python math suites, 3 new + 2 fixed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E2.4** `learning_materials/05.recursion_and_backtracking.tex` *(Completed 2026-12-14 — 29 → 50 pages, 0 errors, 0 warnings, `cpp_checked=14`, 16/16 Python math suites, 2 new + 3 upgraded/fixed TikZ/`forest` diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E2.5** `learning_materials/06.dynamic_programming.tex` *(Completed 2026-12-17 — 44 → 68 pages, 0 errors, 0 warnings, `cpp_checked=18`, 35/35 Python math checks, 3 new + 3 fixed TikZ diagrams, Phase E2 `--book` check passed, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*

### Phase E3: Core Problem-Solving Workhorses (Stage-Gated: 1 Stage / User Prompt)
- [x] **E3.1** `learning_materials/07.graph_algorithms.tex` *(Completed 2026-12-18 — 39 → 61 pages, 0 errors, 0 warnings, `cpp_checked=14`, 24/24 Python math suites, 2 new + 7 upgraded/fixed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E3.2** `learning_materials/08.binary_search.tex` *(Completed 2026-12-20 — 28 → 53 pages, 0 errors, 0 warnings, `cpp_checked=9`, 56/56 Python math checks, 2 new + 4 updated/renamed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E3.3** `learning_materials/09.string_algorithms.tex` *(Completed 2026-12-23 — 32 → 58 pages, 0 errors, 0 warnings, `cpp_checked=6`, 38/38 Python math suites, 2 new + 3 upgraded/fixed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E3.4** `learning_materials/10.greedy_algorithms.tex` *(Completed 2026-12-23 — 32 → 54 pages, 0 errors, 0 warnings, `cpp_checked=8`, 35/35 Python math suites, 4 new + 3 upgraded/fixed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E3.5** `learning_materials/11.monotonic_stacks_and_queues.tex` *(Completed 2026-12-25 — 36 → 62 pages, 0 errors, 0 warnings, `cpp_checked=13`, 39/39 Python math suites, 3 new + 3 fixed TikZ diagrams, 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E3.6** `learning_materials/13.two_pointers_and_sliding_window.tex` *(Completed 2026-12-26 — 35 → 55 pages, 0 errors, 0 warnings, `cpp_checked=5`, 40/40 Python math checks, 2 new + 5 upgraded/split/fixed TikZ diagrams, Phase E3 `--book` check passed, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*

### Phase E4: Specialized Structures, Bits & Geometry (Stage-Gated: 1 Stage / User Prompt)
- [x] **E4.1** `learning_materials/12.bit_manipulation_and_bitmasks.tex` *(Completed 2026-12-26 — 31 → 61 pages, 0 errors, 0 warnings, `cpp_checked=5`, 29/29 Python math suites, 3 new + 3 upgraded TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E4.2** `learning_materials/14.heaps_and_priority_queues.tex` *(Completed 2026-12-26 — 36 → 56 pages, 0 errors, 0 warnings, `cpp_checked=8`, 36/36 Python math suites, 2 new + 3 upgraded TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E4.3** `learning_materials/15.trees_and_bsts.tex` *(Completed 2026-12-29 — 37 → 60 pages, 0 errors, 0 warnings, `cpp_checked=8`, 34/34 Python math suites, 3 new + 5 upgraded/fixed TikZ diagrams, 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E4.4** `learning_materials/16.fenwick_and_segment_trees.tex` *(Completed 2026-12-29 — 40 → 66 pages, 0 errors, 0 warnings, `cpp_checked=9`, 40/40 Python math checks across 12 suites, 3 new + 4 repaired/prefixed TikZ diagrams, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E4.5** `learning_materials/17.computational_geometry.tex` *(Completed 2026-12-30 — 42 → 69 pages, 0 errors, 0 warnings, `cpp_checked=7`, 46/46 Python math checks across 11 suites, 4 new + 5 repaired/prefixed TikZ diagrams, Phase E4 `--book` check passed at 1031 pages with 0 errors and 0 warnings after removing Module 12's `xltabular` caption, 3-Agent Post-Write Sign-Off passed in Round 2 with 3 final Page 22/23–24/67 layout fixes visually verified)*

### Phase E5: Meta Guides & Full Compendium Finalization
- [x] **E5.1** `learning_materials/00.cpp_reference.tex` *(Completed 2027-01-02 — 22 → 40 pages, 0 errors, 0 warnings, `cpp_checked=11` all reflowed $\le 73$ cols + ASan/UBSan verified, 12/12 Python/C++23 audit suites, 3 new + 2 repaired/prefixed TikZ diagrams, 18 singular `\idxterm` hooks, 37 `\modlink` links, `--book` gate passed, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E5.2** `learning_materials/00.problem_solving_guide.tex` *(Completed 2027-01-02 — 24 → 42 pages, 0 errors, 0 warnings, 0 non-exempt interactivity hits, 8/8 Python math suites including 74,989-triple Generalized Euler check, 4 rebuilt/prefixed TikZ figures, 14 singular `\idxterm` hooks, 5 Clean-Slate Rewrites, 100% Pending Sync Queue drained across `00B` & `m01`–`m17`, 15 disguised drills covering 17/17 modules, breakable `xltabular` Version History, `--book` gate passed at 1,066 pages, unanimous 3-Agent Post-Write Sign-Off passed in Round 2)*
- [x] **E5.3 Full Compendium Rebuild & Existing-19 Audit:** *(Completed 2027-01-02 — `complete_study_guide.pdf` rebuilt at 1,066 pages covering all 19 modules and 162 verified C++23 listings; `--all --book --strict-dir --cpp --pdf` passed 20/20 files with 0 errors, 0 warnings, 0 unresolved `??` refs, 0 non-exempt interactivity hits, 344 `\idxterm` hooks / 337 unique / 0 case collisions; 13 targeted sample pages visually verified)*
  - [x] Updated `complete_study_guide.tex` L378–379 (`17 Connected Algorithmic Monographs` + `162 Verified C++23 Listings`) and verified zero non-exempt interactivity wording across all 20 `.tex` files.
  - [x] Ran `python3 learning_materials/verify_learning_materials.py --all --book --strict-dir --cpp --pdf` (20/20 PASS, 0 errors, 0 warnings, 0 unresolved `??`).
  - [x] Visually inspected 13 targeted sample pages of `complete_study_guide.pdf` (Cover p. 1, Study Roadmap p. 2, Master TOC pp. 3–4 & 7, openers for `00A`/`00B`/`02`/`17` at pp. 8, 49, 144, 995, and the full 4-page Alphabetical Concept Index pp. 1063–1066) before advancing to **Phase E6**.

### Phase E6: New Foundational Module — `00.data_structures.tex` (`00C`) & Compendium Integration
- [ ] **E6.1 Author New Monograph `learning_materials/00.data_structures.tex` (`00C` / `m00c`)** *(Stage-Gated: 1 Stage / User Prompt — apply Greenfield Adaptation Rules above)*:
  - **Target Scope (Strict Home vs. Consumer Boundary — no duplicating derivations from `00B`, `07`, `09`, `11`, `13`, `14`–`16`):**
    1. *Memory Models & Contiguous Arrays:* Stack vs. heap, cache locality, dynamic array amortized $O(1)$ doubling (accounting / potential intuition), in-place shifts/rotations, and circular ring buffers.
    2. *Linked Lists (Singly & Doubly Linked — Deep Core Focus):* Node layout & pointer-rewiring discipline (draw arrows before editing pointers), **Dummy / Sentinel Head** trick, **In-Place Reversal** (`prev`/`curr`/`next` iterative, recursive, sub-list `[L, R]`, and $k$-group reversal), **Fast & Slow Pointers on Lists** (exact odd/even middle, merge-sort split, $k$-th from end, palindrome check; cross-referencing `\modlink{m13}{Module~13}` for Floyd's cycle-entry proof), **Merging, Partitioning, Splicing & Deep-Copy with Random Pointers**, **Doubly Linked Lists** (circular sentinel head/tail, $O(1)$ detach/splice/move-to-front), and **C++23 Ownership & Memory Safety** (raw `ListNode*` for standard problem interfaces vs. `std::unique_ptr`, arena/index-pool lists, and `std::list`/`std::forward_list` cross-referenced to `\modlink{m00b}{Module~00B}`).
    3. *Foundational Stacks, Queues & Deques:* LIFO/FIFO invariants, array vs. linked vs. circular-buffer backing, balanced-brackets/parsing stacks, Min-Stack, Queue-via-Two-Stacks (cross-referencing `\modlink{m11}{Module~11}` for monotonic variants).
    4. *Hash Tables (Hash Maps & Hash Sets):* Buckets, separate chaining vs. open addressing, load factor & amortized $O(1)$ rehashing, worst-case $O(N)$ collision traps & custom/randomized hashing, and core problem-modeling patterns (complement lookup, frequency/grouping maps, first-seen index maps).
    5. *Composite Structures:* **LRU Cache** (Hash Map + Doubly Linked List for $O(1)$ `get`/`put`) and **$O(1)$ Insert / Delete / GetRandom** (Hash Map + Dynamic Array swap-with-last).
    6. *Gateway Map to Specialized Structures:* Concise routing table handing off to `\modlink{m07}{Module~07}` (DSU), `\modlink{m09}{Module~09}` (Trie), `\modlink{m11}{Module~11}` (Monotonic Stacks/Queues), `\modlink{m14}{Module~14}` (Heaps), `\modlink{m15}{Module~15}` (Trees/BSTs), and `\modlink{m16}{Module~16}` (Fenwick/Segment Trees).
  - **Deliverables:** `learning_materials/00.data_structures.tex` and `learning_materials/00.data_structures.pdf` passing `verify_learning_materials.py --strict-dir --cpp --pdf`, full Python trace/complexity audit, PNG visual inspection, and unanimous 3-Agent Post-Write Sign-Off (`post-human` veto gate).
- [ ] **E6.2 Compendium, Triage Guide & Skill Integration (Final Sync & `--book` Audit):**
  - Update `learning_materials/00.problem_solving_guide.tex`: register `00C. Data Structures` (`\modlink{m00c}{...}`) in the Module Registry, add Linked List / Stack-Queue / Hash Table / LRU Cache / Randomized Set symptom & complexity rows, append one `YYYY-MM-DD` Version History row, compile, and visually verify updated pages.
  - Update `learning_materials/00.cpp_reference.tex`: add `\modlink{m00c}{Module~00C}` cross-references in Section 1 (Containers and Memory Growth), append one `YYYY-MM-DD` Version History row, and recompile cleanly.
  - Update `learning_materials/complete_study_guide.tex`: expand Track 0 of the Visual Study Roadmap DAG from 2 cards (`00A`, `00B`) to 3 cards (`00A`, `00B`, `00C`), add `\includemodule{m00c}{00C. Data Structures}{Module 00C: Data Structures}{00.data_structures.tex}`, and update cover counts (`20 Modules` + exact recounted verified C++23 listings).
  - Update `.agents/skills/learning-materials/SKILL.md`: add `00.data_structures.tex`/`.pdf` and canonical target ID `m00c` to the File Naming & `\modlink` registries.
  - Run `python3 learning_materials/verify_learning_materials.py --all --book --strict-dir --cpp --pdf` (0 errors, 0 warnings, 0 unresolved `??`).
  - Visually inspect targeted sample pages (`--pages`) of `complete_study_guide.pdf` (Cover, 3-card Track 0 Study Roadmap, Master TOC, `00C` opener & diagram pages, and Alphabetical Concept Index).
  - Mark this plan complete and hand off cleanly to **Phase 5: Catch2 v3 Blank-Skeleton Katas** in `.agents/plans/learning_materials_v2_upgrades.md`.

---

## Pending `00.problem_solving_guide.tex` Sync Queue (Drained in Phase E5.2)

> **Status:** `DRAINED (2027-01-02 in E5.2)` — 100% of queued items below (`00B` and `m01`–`m17`) have been integrated into `learning_materials/00.problem_solving_guide.tex` and verified via Round-2 Post-Write Sign-Off.

During Phases E1–E4, whenever a module adds a new problem-modeling pattern, signal phrasing, complexity row, or Glossary term that belongs in `00.problem_solving_guide.tex`, append a concise bullet here instead of editing `00.problem_solving_guide.tex` 17 times:

- *(From E1.1 `02.modular_arithmetic.tex`):* Add symptom rows routing to `\modlink{m02}{Mod.~02}`:
  - `"subarray sum divisible by K"` $\to$ Prefix-Sum Residue Buckets (`\modlink{m02}{02} / \modlink{m04}{04}`).
  - `"non-coprime periodic collision"` / `"ax \equiv b \pmod m"` $\to$ Generalized CRT / Linear Congruence (`\modlink{m02}{Mod.~02}`).
  - `"invert N numbers mod p"` / `"batch inverses"` $\to$ Linear / Montgomery Batch Inverse (`\modlink{m02}{Mod.~02}`).
  - `"huge decimal string mod m"` / `"power tower a^{b^c} mod m"` $\to$ Horner Mod / Generalized Euler Reduction (`\modlink{m02}{Mod.~02}`).
- *(From E1.3 `02.modular_arithmetic.tex`):* Additional symptom rows routing to `\modlink{m02}{Mod.~02}`:
  - `"expected value mod p"` / `"running product or ratio mod p with zero factors"` $\to$ Modular Fractions & $p$-adic Valuation `(non_p_prod, zero_count)` (`\modlink{m02}{Mod.~02}`).
  - `"longest subarray sum divisible by K (with negatives)"` $\to$ Prefix-Sum First-Index Map `first_idx[safe_mod(P[i], K)]` (`\modlink{m02}{02} / \modlink{m04}{04}`).
  - `"nested non-coprime power tower a^{b^c} mod n"` $\to$ Generalized Euler with saturating threshold `x < m ? x : m + (x % m)` (`\modlink{m02}{Mod.~02}`).
- *(From E2.1 `01.combinatorics_permutations.tex`):* Add symptom rows routing to `\modlink{m01}{Mod.~01}`:
  - `"distribute identical items with max cap u per bin"` $\to$ Stars & Bars + PIE (`\modlink{m01}{Mod.~01}`).
  - `"choose k non-adjacent elements from n"` $\to$ Gap / Spacer Method $\binom{n-k+1}{k}$ (`\modlink{m01}{Mod.~01}`).
  - `"non-negative sum <= n"` $\to$ Slack-Variable Stars & Bars $\binom{n+k}{k}$ (`\modlink{m01}{Mod.~01}`).
  - `"C(n, k) mod p with n <= 10^12, small k"` $\to$ $O(k)$ modular product / Lucas's Theorem (`\modlink{m01}{Mod.~01}`).
- *(From E2.2 `03.number_theory.tex`):* Add symptom rows routing to `\modlink{m03}{Mod.~03}`:
  - `"max GCD pair"` / `"count pairs with GCD = g"` / `"batch divisor tables over values <= 10^6"` $\to$ Harmonic Divisor Sieve $O(M \log M)$ (`\modlink{m03}{Mod.~03}`).
  - `"GCD after adding shift x to all elements"` / `"GCD after deleting one element"` $\to$ Difference-Invariant GCD ($\gcd(a_1 + x, D)$) / Prefix-Suffix GCD (`\modlink{m03}{Mod.~03}`).
  - `"trailing zeros of n!"` / `"highest power of prime p dividing n! or C(n, k)"` $\to$ Legendre's Formula $O(\log_p n)$ (`\modlink{m03}{Mod.~03}`).
  - `"single primality test for 10^{14} < N < 2^{64}"` $\to$ 12-Base Deterministic Miller--Rabin (`\modlink{m03}{Mod.~03}`).
- *(From E2.3 `04.sequences_and_series.tex`):* Add symptom rows & notes routing to `\modlink{m04}{Mod.~04}`:
  - `"count subarrays with sum divisible by k (with negatives)"` / `"longest subarray with equal 0s and 1s"` $\to$ Prefix Sum + Hash Map (`((pref % k) + k) % k` / `0 -> -1` + earliest-index map, `\modlink{m04}{Mod.~04}`).
  - `"max concurrent intervals / peak load over huge coordinates up to 10^{18}"` $\to$ Sparse Event-Sweep Difference Array $O(Q \log Q)$ (`\modlink{m04}{Mod.~04}`).
  - `"batch add v to submatrices on a static 2D grid"` $\to$ 2D Difference Array ($O(1)$ 4-corner update + $O(RC)$ sweep, `\modlink{m04}{Mod.~04}`).
  - `"static range XOR queries"` / `"product or aggregate of all elements except A[i] without division"` $\to$ Prefix XOR / Prefix-Suffix Split (`\modlink{m04}{Mod.~04}`).
  - Constraint Sieve note: nested divisor/multiple loops $\sum_{d=1}^{N} \lfloor N/d \rfloor = N \cdot H_N$ run in $O(N \log N)$ via Harmonic Series (`\modlink{m04}{Mod.~04}`).
- *(From E2.4 `05.recursion_and_backtracking.tex`):* Add symptom rows routing to `\modlink{m05}{Mod.~05}`:
  - `"split a short string into all valid palindromes, IPv4 octets, or dictionary segments (N <= 16)"` $\to$ Prefix-Slice Backtracking with zero-copy `std::string_view` (`\modlink{m05}{Mod.~05}`).
  - `"find whether a path/word exists in a 2D grid without reusing cells"` / `"Sudoku / board CSP"` $\to$ In-Place Mark-and-Restore + `bool` Early-Exit Backtracking + MRV ordering (`\modlink{m05}{Mod.~05}`).
  - `"all positive combinations summing to target T (with reuse)"` / `"partition N <= 16 positive weights into K equal-sum groups"` $\to$ Combination Sum (sorted early `break`) / $K$-Buckets (descending fail-fast + `if (buckets[j] == 0) break;`, `\modlink{m05}{Mod.~05}`).
- *(From E2.5 `06.dynamic_programming.tex`):* Add symptom rows routing to `\modlink{m06}{Mod.~06}`:
  - `"fill knapsack to exact weight W (not <= W)"` $\to$ Exact-Capacity 0/1 Knapsack (`dp[0] = 0`, `dp[1..W] = -INF`, `\modlink{m06}{Mod.~06}`).
  - `"at most k_i copies of each item within budget W"` $\to$ Bounded Knapsack via Power-of-Two Binary Splitting $O(N \cdot W \cdot \log K)$ (`\modlink{m06}{Mod.~06}`).
  - `"max nested 2D boxes / envelopes (w, h) with strict w_1 < w_2, h_1 < h_2"` $\to$ 2D Dominance Sort $(w \uparrow, h \downarrow)$ + $O(N \log N)$ Patience-Sorting LIS (`\modlink{m06}{Mod.~06}`).
  - `"split sequence into k contiguous blocks minimizing total or max block cost"` $\to$ Prefix-Partition DP `dp[i][k]` (`\modlink{m06}{Mod.~06}`).
  - `"partition N <= 15 tasks into fewest bounded-capacity groups"` / `"sparse forward transitions"` $\to$ $O(3^N)$ Submask Enumeration (`sub = (sub - 1) & mask`) / Push DP (`\modlink{m06}{Mod.~06}`).
  - `"maximum-weight subset of non-overlapping intervals (N <= 10^5)"` $\to$ Weighted Interval Scheduling (sort by finish time + `upper_bound` predecessor, $O(N \log N)$, `\modlink{m06}{Mod.~06}`).
- *(From E3.1 `07.graph_algorithms.tex`):* Add symptom rows routing to `\modlink{m07}{Mod.~07}`:
  - `"nearest exit / spreading fire / simultaneous distance from K starting sources"` $\to$ Multi-Source BFS (seed all $K$ sources at `dist = 0` in one FIFO queue, $O(V + E)$, `\modlink{m07}{Mod.~07}`).
  - `"shortest path with edge weights strictly 0 or 1"` $\to$ 0-1 BFS via `std::deque` (`push_front` on $w = 0$, `push_back` on $w = 1$, $O(V + E)$, `\modlink{m07}{Mod.~07}`).
  - `"shortest path with at most K free coupons / wall breaks / keys"` $\to$ State-Space / Layered Graph BFS & Dijkstra (`dist[u][k]`, `\modlink{m07}{Mod.~07}`).
  - `"shortest or longest (critical) path on a weighted DAG (even with negative weights)"` $\to$ DAG Topological DP (relax edges in Kahn's order, $O(V + E)$, `\modlink{m07}{Mod.~07}`).
- *(From E3.2 `08.binary_search.tex`):* Add symptom rows routing to `\modlink{m08}{Mod.~08}`:
  - `"unknown upper bound / unbounded monotonic stream / target near front of huge range"` $\to$ Exponential (Galloping) Search (double probe step `1, 2, 4, ...` then bisect `[prev+1, hi]`, $O(C \log D)$, `\modlink{m08}{Mod.~08}`).
  - `"maximize average or ratio \sum v_i / \sum w_i over K items"` $\to$ Parametric Binary Search (linearize $\sum(v_i - \lambda w_i) \ge 0$ + 100-iter continuous bisection, `\modlink{m08}{Mod.~08}`).
  - `"minimize U-shaped cost curve / maximize single-peaked continuous or discrete function"` $\to$ Unimodal / Ternary Search (100-iter trisection on reals or discrete slope BS $f(\text{mid}) < f(\text{mid}+1)$, `\modlink{m08}{Mod.~08}`).
  - `"k-th smallest in row-sorted matrix, multiplication table, or implicit pair set"` $\to$ Value-Space Counting Binary Search (smallest $v$ with $\text{count}(\le v) \ge k$, no phantom gap values, `\modlink{m08}{Mod.~08}`).
- *(From E3.3 `09.string_algorithms.tex`):* Add symptom rows routing to `\modlink{m09}{Mod.~09}`:
  - `"arbitrary-substring LCP / lexicographical comparison / minimal cyclic shift"` $\to$ Binary Search + Prefix Double Rolling Hash (`longestCommonPrefix` / `compareSubstrings`, $O(\log N)$ per query / $O(N \log N)$ minimal shift, `\modlink{m09}{Mod.~09}`).
  - `"maximum XOR subarray"` $\to$ Prefix XOR (`\modlink{m12}{Mod.~12}`) + Bitwise Trie (`maxXorSubarray`, $O(N \cdot W)$, `\modlink{m09}{Mod.~09}`).
  - `"prefix frequency counts / dynamic dictionary word deletion"` $\to$ Augmented Flat Vector-Pool Trie (`pass_count`, `end_count`, lazy `erase`, $O(L)$ per op, `\modlink{m09}{Mod.~09}`).
  - `"O(1) arbitrary palindrome slice query / O(N) total palindrome count"` $\to$ Manacher radii (`P[l+r+1] >= r-l+1`, $\sum \lfloor(P[i]+1)/2\rfloor$) or Forward + Reverse Double Hash (`\modlink{m09}{Mod.~09}`).
  - `"all borders / count occurrences of every prefix in O(N) / pattern-avoiding string DP"` $\to$ KMP border chain (`k = pi[k-1]`), reverse accumulation (`cnt[pi[i-1]] += cnt[i]`), and KMP Prefix Automaton ($\operatorname{aut}[i][c]$, `\modlink{m09}{Mod.~09}`).
  - `"multi-pattern search (K patterns, total length S)"` $\to$ Length-Bucketed Double Hash ($O(N\sqrt{S} + S)$) or Aho-Corasick Automaton horizon note (`\modlink{m09}{Mod.~09}`).
- *(From E3.4 `10.greedy_algorithms.tex`):* Add symptom rows & complexity updates routing to `\modlink{m10}{Mod.~10}`:
  - `"minimum arrows / points to hit every closed interval"` $\to$ Interval Piercing (sort closed $[s, f]$ by $f_i$, shoot at $f_i$ on strict $s_i > x_{\text{arrow}}$, $O(N \log N)$, `\modlink{m10}{Mod.~10}`).
  - `"peak simultaneous bandwidth / load across windows"` / `"merge overlapping busy blocks"` $\to$ 1D Weighted Sweep-Line (`-w` before `+w` on half-open ties) & Interval Merging ($O(N \log N)$, `\modlink{m10}{Mod.~10}`).
  - `"merge K files/ropes at a time with additive cost"` $\to$ $K$-ary Huffman / Min-Heap with dummy-zero padding until $(N - 1) \equiv 0 \pmod{K - 1}$ ($O(N \log N)$, `\modlink{m10}{Mod.~10}`).
  - `"minimum pairs / boats holding at most 2 items under cap L"` $\to$ Opposite-Direction Heavy+Light Two-Pointer Pairing ($O(N \log N)$, `\modlink{m10}{Mod.~10}`).
  - `"fewest intervals / clips / cameras covering [0, L]"` $\to$ Minimum Interval Cover (sort by start $s_i$, greedily extend furthest end from $s_i \le \text{covered}$, $O(N \log N)$ vs. $O(N)$ Jump Horizon, `\modlink{m10}{Mod.~10}`).
  - `"maximum courses / jobs before deadlines"` / `"minimum highway refueling stops"` $\to$ Regret-Heap ("Undo Button") Greedy (sort by deadline + max-heap eviction when over budget, $O(N \log N)$, `\modlink{m10}{Mod.~10}` + `\modlink{m14}{Mod.~14}`).
  - `"minimize weighted completion time sum(w_i C_i)"` / `"minimize max lateness"` / `"largest concatenated integer"` / `"minimum initial disk/energy buffer"` $\to$ Adjacent-Swap Comparator Derivation (Smith's Rule $w_a t_b > w_b t_a$, EDF, `a + b > b + a`, descending $r_i - c_i$, $O(N \log N)$, `\modlink{m10}{Mod.~10}`).
  - `"higher rating than left or right neighbor must receive more"` $\to$ Two-Pass Bidirectional Local Greedy (forward + backward `std::max` passes, $O(N)$, `\modlink{m10}{Mod.~10}`).
- *(From E3.5 `11.monotonic_stacks_and_queues.tex`):* Add symptom rows, complexity updates & False-Friends notes routing to `\modlink{m11}{Mod.~11}`:
  - `"puddle / trapped water volume between uneven elevation bars"` $\to$ Decreasing Monotonic Stack Horizontal Basin Layering (`(min(H[L], H[R]) - H[mid]) * (R - L - 1)`, $O(N)$, `\modlink{m11}{Mod.~11}`).
  - `"largest all-1s / clear rectangle inside an R x C binary grid"` $\to$ 2D Binary Matrix $\to$ Histogram Reduction (rolling column heights + 1D histogram solver, $O(RC)$ time / $O(C)$ aux., `\modlink{m11}{Mod.~11}`).
  - `"lexicographically smallest subsequence keeping every distinct character once"` $\to$ Availability-Guarded Lexicographical Monotonic Stack (`last_pos[top] > i` + `in_stack`, $O(N)$, `\modlink{m11}{Mod.~11}`).
  - `"circular next greater/smaller"` / `"online stock span"` / `"duplicate-safe visible people in line"` $\to$ Circular `$2N$` Unrolling (`if (i < n)` push guard) / Online PGE Stack / Duplicate-Safe R-to-L Stack (`pop <`, `+1` blocker, `pop ==`), $O(N)$ (`\modlink{m11}{Mod.~11}`).
  - `"longest subarray with max - min <= L"` $\to$ Dual Monotonic Deques (`max_dq` + `min_dq`) + Two Pointers ($O(N)$, `\modlink{m11}{Mod.~11}` + `\modlink{m13}{Mod.~13}`).
  - `"shortest subarray with sum >= S allowing negative numbers"` / `"max subarray sum with length in [A, B]"` $\to$ 64-bit Prefix Sums + Increasing Monotonic Deque ($O(N)$, `\modlink{m11}{Mod.~11}`, contrasting plain two pointers in `\modlink{m13}{Mod.~13}`).
  - `"DP recurrence dp[i] = c(i) + min/max over trailing window [i - K, i - 1]"` $\to$ Monotonic Queue DP Optimization ($O(NK) \to O(N)$, $O(K)$ aux., `\modlink{m11}{Mod.~11}` + `\modlink{m06}{Mod.~06}`).
  - `"build min/max Cartesian tree (in-order = array order, heap property) in O(N)"` $\to$ Increasing Monotonic Stack Right-Spine Builder ($O(N)$, `\modlink{m11}{Mod.~11}`, bridging `\modlink{m15}{Mod.~15}` / `\modlink{m16}{Mod.~16}`).
  - False-Friends Table: distinguish sliding-window min/max (`\modlink{m11}{Mod.~11}`) from sliding-window $K$-th largest/median (`\modlink{m14}{Mod.~14}` / `\modlink{m15}{Mod.~15}`) and 2nd-greater element to the right.
- *(From E3.6 `13.two_pointers_and_sliding_window.tex`):* Add symptom rows & False-Friends notes routing to `\modlink{m13}{Mod.~13}`:
  - `"pick K items from either end"` / `"min removals from both ends"` / `"circular wrap-around length-K slice"` $\to$ Complementary Inner Window ($N - K$) / Circular Modulo Wrap `A[r % N]` ($O(N)$, `\modlink{m13}{Mod.~13}`).
  - `"count pairs with sum <= T"` / `"valid triangles A[L] + A[R] > A[k]"` vs. `"pairs with difference A[R] - A[L] <= D"` $\to$ Converging Bulk Count (`ans += R - L`) vs. Same-Direction Difference Window ($O(N)$ / $O(N^2)$, `\modlink{m13}{Mod.~13}`).
  - `"merge two sorted arrays in place"` / `"intersect two sorted interval lists"` / `"subsequence check"` / `"k-th from end of linked list"` $\to$ Two-Sequence ($O(N + M)$) & Lead-Lag Pointers (`\modlink{m13}{Mod.~13}`).
  - `"state after 10^{18} deterministic transitions in O(1) space"` $\to$ Floyd Phases 1–3 (`entry, \mu, \lambda`) + $f^{(\mu + (K-\mu)\bmod\lambda)}(x_0)$ ($O(\mu + \lambda)$, `\modlink{m13}{Mod.~13}` + `\modlink{m02}{Mod.~02}`).
  - False-Friends Table: pair Container With Most Water (best single pair) vs. Trapping Rain Water ($O(1)$-space Converging Running-Max Dominance in `\modlink{m13}{Mod.~13}` vs. $O(N)$-space Horizontal Monotonic Stack in `\modlink{m11}{Mod.~11}`).
- *(From E4.1 `12.bit_manipulation_and_bitmasks.tex`):* Add symptom rows, Constraint Sieve sync & False-Friends notes routing to `\modlink{m12}{Mod.~12}`:
  - `"subarray XOR equals K"` / `"disjoint lowercase words"` / `"longest substring rearrangeable into a palindrome"` $\to$ Prefix XOR + Frequency Hash Map (`freq[pref ^ K]`, $O(N)$) / 26-Bit Character Presence or Parity Bitmask (`maskA & maskB == 0` / exact + 26 single-bit flips, $O(1)$ / $O(26 \cdot N)$, `\modlink{m12}{Mod.~12}`).
  - `"subarray bitwise OR/AND equals (or closest to) T"` / `"bitwise AND of all integers in [L, R]"` / `"XOR of 0..N"` $\to$ Bitwise Log-Trick ($\le B+1$ distinct suffix values, $O(B \cdot N)$) / Common Binary Prefix (`bit_width(L ^ R)`, $O(1)$) / Period-4 Consecutive XOR ($O(1)$, `\modlink{m12}{Mod.~12}`).
  - `"maximum XOR of any subset"` / `"can subset XOR form target X"` / `"count distinct subset XORs"` ($N \le 10^5$) $\to$ Linear XOR Basis over $\mathbb{F}_2$ (one pivot per MSB, $2^{\text{rank}}$ span, $O(B \cdot N)$, `\modlink{m12}{Mod.~12}`, contrasting Bitwise Trie max-XOR *pair* in `\modlink{m09}{Mod.~09}`).
  - `"sum of pairwise XOR/AND/OR over all i < j"` / `"single element among K copies (including negatives)"` $\to$ Column Ledger Accounting ($O(B \cdot N)$, unsigned `std::bit_cast` for bit 31, `\modlink{m12}{Mod.~12}`).
  - `"1-bit adjacent ordering of 2^N states"` / `"sum over all submasks for every mask (N <= 20)"` / `"0/1 subset sum up to S <= 10^5 or dense graph common neighbors"` $\to$ Binary Gray Code $G(i) = i \oplus (i \gg 1)$ / SOS DP ($O(N \cdot 2^N)$) / `std::bitset<M>` Word-Level Parallelism ($O(N \cdot M / 64)$, `\modlink{m12}{Mod.~12}`).
  - Constraint Sieve & Bitmask DP Split: Submask Partition DP $N \le 15$ ($O(3^N)$), 2D TSP Bitmask DP $N \le 18$ ($O(N^2 \cdot 2^N)$), 1D `popcount` Assignment DP & SOS DP $N \le 20$ ($O(N \cdot 2^N)$), Meet-in-the-Middle $N \le 40$ (`\modlink{m05}{Mod.~05}`).
- *(From E4.2 `14.heaps_and_priority_queues.tex`):* Add symptom rows & complexity updates routing to `\modlink{m14}{Mod.~14}`:
  - `"cancel job by ID / update job priority dynamically (duplicate priorities allowed)"` $\to$ ID-/Version-Stamped Lazy-Deletion Heap (`UpdatableMinHeap`, $O(\log M)$ update / $O(1)$ cancel) or Indexed Binary Heap (`pos[id]`, $O(\log N)$ strict $O(N)$ RAM, `\modlink{m14}{Mod.~14}`).
  - `"task scheduler with uniform cooldown d / capital-gated project unlocks"` / `"minimum refuel stops / max courses before deadlines"` $\to$ Ready Max-Heap + Cooldown FIFO Queue / Threshold-Unlock Sweep / Regret Greedy Max-Heap ($O(N \log N)$, `\modlink{m14}{Mod.~14}` + `\modlink{m10}{Mod.~10}`).
  - `"K pairs with smallest sums from two sorted arrays"` / `"smallest range covering K sorted lists"` $\to$ Disguised 2D $K$-Way Frontier (canonical-parent rule / $K$-way min-heap + `cur_max`, $O(K + N \log K)$, `\modlink{m14}{Mod.~14}`).
  - `"running p-th percentile / sliding-window sum of K smallest elements"` $\to$ Generalized Two-Heap $|L| = K$ Partition (`sum_lo`) + Compacted Dual Lazy-Deletion Sliding Window Median ($O(N \log K)$ time / $O(K)$ space via $2K$ Floyd compaction, `\modlink{m14}{Mod.~14}`).
- *(From E4.3 `15.trees_and_bsts.tex`):* Add symptom rows & complexity updates routing to `\modlink{m15}{Mod.~15}`:
  - `"sum of distances / aggregate from every node as root"` $\to$ Rerooting Tree DP (two-pass bottom-up `sub`/`down` + $O(1)$ top-down root shift `ans[c] = ans[u] + w * (N - 2 * sub[c])`, $\Theta(N)$, `\modlink{m15}{Mod.~15}`).
  - `"add +d to all nodes or edges along M tree paths (offline)"` $\to$ Tree Difference Array + LCA (`+d/+d/-d/-d` vertex or `+d/+d/-2d` edge tags + one bottom-up sum, $O((N + M)\log N)$, `\modlink{m15}{Mod.~15}`).
  - `"heaviest / narrowest edge on static tree path u..v (Q queries)"` $\to$ Binary Lifting Path Aggregates (parallel associative + commutative `agg[v][k]` jump table alongside `up[v][k]`, $\Theta(N \log N)$ build / $O(\log N)$ query, `\modlink{m15}{Mod.~15}`).
  - `"minimize max distance to any node / all node eccentricities"` $\to$ Tree Centers (onion-peeling leaf trim to $1$--$2$ centers) / 3-BFS Eccentricities from diameter endpoints ($w \ge 0$, $\Theta(N)$, `\modlink{m15}{Mod.~15}`).
  - `"dynamic root-to-node path sum on a tree"` $\to$ Length-$2N$ Entry/Exit Euler Tour (`+w` on entry, `-w` on exit + Fenwick BIT, $O(\log N)$, `\modlink{m15}{Mod.~15}` + `\modlink{m16}{Mod.~16}`).
- *(From E4.4 `16.fenwick_and_segment_trees.tex`):* Add symptom rows & False-Friends refinements routing to `\modlink{m16}{Mod.~16}`:
  - `"leftmost index in [l, r] with A[i] >= X"` / `"bin packing with live updates"` $\to$ Recursive Segment Tree Walk (`find_first`, $O(\log N)$ pruned left-first descent, `\modlink{m16}{Mod.~16}`).
  - `"count distinct elements in Q static ranges [l, r] (offline)"` $\to$ Coordinate Compression + Offline Sweep-Line BIT (`last_pos` toggle sorted by $r$, $O((N+Q)\log N)$, `\modlink{m16}{Mod.~16}`).
  - `"interleaved range multiply, range add, and range assign mod M"` $\to$ Affine Lazy Segment Tree ($4N$, unified tag $(a, b)$ with identity $(1, 0)$, $O(\log N)$, `\modlink{m16}{Mod.~16}`).
  - `"strictly online point updates and range sums over [0, 10^9]"` $\to$ Implicit (Dynamic) Vector-Pool Segment Tree ($O(Q \log U)$ time/memory, `\modlink{m16}{Mod.~16}`).
  - `"live 2D grid point additions + subrectangle sum queries"` $\to$ 2D Fenwick Tree (`Fenwick2D`, $O(\log R \log C)$ + 4-term inclusion-exclusion, `\modlink{m16}{Mod.~16}`).
  - False-Friends Refinements: clarify (a) zero updates alone does NOT imply Prefix Sums (static non-invertible $\min/\max/\gcd$ need static SegTree/Sparse Table; static distinct-range queries need Offline Sweep + BIT) and (b) dynamic Fenwick Trees require a **commutative (Abelian) group** (non-commutative invertible $GL_2(\mathbb{R})$ matrices require a Segment Tree).
- *(From E4.5 `17.computational_geometry.tex`):* Add symptom rows & complexity refinements routing to `\modlink{m17}{Mod.~17}`:
  - `"sort N points 360 deg around a pivot without floats"` $\to$ Exact Two-Half-Plane Polar Sort (`polar_less` via 128-bit `cross > 0` + `(0,0)` guard, $O(N \log N)$, `\modlink{m17}{Mod.~17}`).
  - `"closest point on a wall/segment"` / `"FOV cone"` / `"mirror bounce"` $\to$ Clamped Point-to-Segment Projection ($t \in [0, 1]$) / Squared Dot-Cross ($O(1)$, `\modlink{m17}{Mod.~17}`).
  - `"fast 3D bounding-box ray test (BVH internal nodes)"` $\to$ Kay--Kajiya Ray--AABB Slab Test (explicit $d = 0$ `NaN` guard, $O(1)$, `\modlink{m17}{Mod.~17}`).
  - `"count integer grid points strictly inside a simple polygon"` $\to$ Shoelace ($|2A|$ via `__int128`) + Pick's Theorem ($|2A| = 2I + B - 2$, $B = \sum \gcd(|\Delta x_i|, |\Delta y_i|)$, $O(N \log M)$, `\modlink{m17}{Mod.~17}` + `\modlink{m03}{Mod.~03}`).
  - `"farthest pair of N <= 10^5 points (diameter)"` $\to$ Andrew's Monotone Chain + Rotating Calipers ($O(N \log N)$ build + $O(H)$ antipodal sweep, `\modlink{m17}{Mod.~17}` + `\modlink{m13}{Mod.~13}`).
  - `"closest pair of N <= 10^5 points in 2D"` $\to$ Closest Pair Sweep-Line (`std::set` $Y$-window of $d \times 2d$, $\le 8$ candidates/pt, $O(N \log N)$, `\modlink{m17}{Mod.~17}`).
  - Complexity Refinement: update Sweep-and-Prune (SAP) bound to $O(N \log N + K_X)$ ($X$-overlapping pairs, noting vertical-stack $\Theta(N^2)$ trap & axis-variance / Segment Tree on $Y$ fix via `\modlink{m16}{Mod.~16}`).
- *(From E5.1 `00.cpp_reference.tex`):* Update Module Registry (`\modlink{m00b}{00. C++ Reference}`, L852) summary to reflect expanded C++23 coverage: overflow-safe `std::midpoint` & `INF = max()/4`, `<bit>` & `std::bitset<M>` word-level DP, C++23 views cookbook (`enumerate`, `pairwise`, `slide`, `ranges::to`), `std::span` + flat-buffer `std::mdspan`, `std::optional` / `std::expected` + RAII ownership ladder, C++23 deducing `this` recursive lambdas, associative container traps ($O(N)$ free `lower_bound(set)`, silent `mp[k]` insert), and randomized `SplitMix64` anti-hack hashing.

---

## Progress Matrix (Live Agent Tracker)

Mark a cell `DONE (YYYY-MM-DD)` **only** after passing all five pipeline stages (Stage 1 Blind 5-Persona Audit, Stage 2 Triage & Brief, Stage 3A Code/Diagrams, Stage 3B Fresh Prose Rewrite, and Stage 4 Verification + Full Python Math Audit + 3-Agent Post-Write Sign-Off + Cleanup).

| Deliverable | 5-Persona Audit | Rewrite & Math Verify | Visual & Post-Write Sign-Off | Status |
|---|---|---|---|---|
| **E0.1:** Align `.agents/skills/learning-materials/SKILL.md` + `canonical_preamble.tex` | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **E0.2:** Pre-Pilot Tooling (`verify_learning_materials.py`) & `complete_study_guide.tex` Parity | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **E1.1 (Pilot 1):** `02.modular_arithmetic.tex` *(baseline overhaul; exposed numeric-cap dryness)* | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **E1.2 (Gate 1):** User Pilot Review & Rubric Calibration *(uncapped depth + Human veto)* | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **E1.3 (Pilot 2):** Deep Re-Elevation of `02.modular_arithmetic.tex` *(calibrated rubric)* | `DONE (2026-12-08)` | `DONE (2026-12-08)` | `DONE (2026-12-08)` | `DONE (2026-12-08)` |
| **E1.4 (Gate 2):** User Pilot Sign-Off Before Phase E2 | N/A | N/A | `DONE (2026-12-08)` | `DONE (2026-12-08)` |
| **E2.1:** `01.combinatorics_permutations.tex` | `DONE (2026-12-11)` | `DONE (2026-12-11)` | `DONE (2026-12-11)` | `DONE (2026-12-11)` |
| **E2.2:** `03.number_theory.tex` | `DONE (2026-12-11)` | `DONE (2026-12-11)` | `DONE (2026-12-11)` | `DONE (2026-12-11)` |
| **E2.3:** `04.sequences_and_series.tex` | `DONE (2026-12-13)` | `DONE (2026-12-13)` | `DONE (2026-12-13)` | `DONE (2026-12-13)` |
| **E2.4:** `05.recursion_and_backtracking.tex` | `DONE (2026-12-14)` | `DONE (2026-12-14)` | `DONE (2026-12-14)` | `DONE (2026-12-14)` |
| **E2.5:** `06.dynamic_programming.tex` | `DONE (2026-12-17)` | `DONE (2026-12-17)` | `DONE (2026-12-17)` | `DONE (2026-12-17)` |
| **E3.1:** `07.graph_algorithms.tex` | `DONE (2026-12-18)` | `DONE (2026-12-18)` | `DONE (2026-12-18)` | `DONE (2026-12-18)` |
| **E3.2:** `08.binary_search.tex` | `DONE (2026-12-20)` | `DONE (2026-12-20)` | `DONE (2026-12-20)` | `DONE (2026-12-20)` |
| **E3.3:** `09.string_algorithms.tex` | `DONE (2026-12-23)` | `DONE (2026-12-23)` | `DONE (2026-12-23)` | `DONE (2026-12-23)` |
| **E3.4:** `10.greedy_algorithms.tex` | `DONE (2026-12-23)` | `DONE (2026-12-23)` | `DONE (2026-12-23)` | `DONE (2026-12-23)` |
| **E3.5:** `11.monotonic_stacks_and_queues.tex` | `DONE (2026-12-25)` | `DONE (2026-12-25)` | `DONE (2026-12-25)` | `DONE (2026-12-25)` |
| **E3.6:** `13.two_pointers_and_sliding_window.tex` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` |
| **E4.1:** `12.bit_manipulation_and_bitmasks.tex` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` |
| **E4.2:** `14.heaps_and_priority_queues.tex` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` | `DONE (2026-12-26)` |
| **E4.3:** `15.trees_and_bsts.tex` | `DONE (2026-12-29)` | `DONE (2026-12-29)` | `DONE (2026-12-29)` | `DONE (2026-12-29)` |
| **E4.4:** `16.fenwick_and_segment_trees.tex` | `DONE (2026-12-29)` | `DONE (2026-12-29)` | `DONE (2026-12-29)` | `DONE (2026-12-29)` |
| **E4.5:** `17.computational_geometry.tex` | `DONE (2026-12-30)` | `DONE (2026-12-30)` | `DONE (2026-12-30)` | `DONE (2026-12-30)` |
| **E5.1:** `00.cpp_reference.tex` | `DONE (2027-01-02)` | `DONE (2027-01-02)` | `DONE (2027-01-02)` | `DONE (2027-01-02)` |
| **E5.2:** `00.problem_solving_guide.tex` | `DONE (2027-01-02)` | `DONE (2027-01-02)` | `DONE (2027-01-02)` | `DONE (2027-01-02)` |
| **E5.3:** `complete_study_guide.pdf` Existing-19 Rebuild & Audit | N/A | `DONE (2027-01-02)` | `DONE (2027-01-02)` | `DONE (2027-01-02)` |
| **E6.1 (NEXT):** New Module `00.data_structures.tex` (`00C` / `m00c`) | `[ ]` *(Blueprint)* | `[ ]` | `[ ]` | `[ ]` |
| **E6.2:** `00C` Compendium, `00A`/`00B`, `SKILL.md` Sync & Final `--book` Audit | N/A | `[ ]` | `[ ]` | `[ ]` |
