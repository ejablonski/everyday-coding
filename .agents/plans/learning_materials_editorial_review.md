# Learning Materials Editorial Review & "Human-to-Human" Expansion Plan

> **Purpose:** Master execution plan and agent handoff tracker for deep, multi-persona proofreading, pedagogical expansion, and voice refinement across every monograph in `learning_materials/`.
>
> **Roadmap Position:** Execute **after** Phase 4 (Actionable Problem-Triage Overhaul) and **strictly before** Phase 5 (Catch2 v3 Katas) in `.agents/plans/learning_materials_v2_upgrades.md`.
>
> **Governing Standard:** Every rule in `.agents/skills/learning-materials/SKILL.md` remains strictly mandatory (canonical preamble, print-first design, platform-agnostic rule, Clean Directory Policy, C++23 checks, visual inspection, and Version History).

---

## Why This Phase Exists (Two Non-Negotiable Directives)

Earlier overhaul passes fixed factual bugs, built a strong visual design, and added structured boxes—yet reading chapters like `learning_materials/02.modular_arithmetic.tex` exposed a core weakness of single-agent batched editing:

1. **Preserve the Visuals and Structure:** The print-first typography, color palette, `tcolorbox` hierarchy, TikZ diagrams, and 10-section structure are already strong and **must be preserved**. Do not redesign the look and feel unless fixing a concrete layout collision or page-flow defect.
2. **Eliminate Dry, Compressed Explanations ("Human Explaining to Another Human"):** Algorithmic and mathematical concepts are genuinely hard. Trying to compress a non-trivial proof, invariant, or algorithm into one dry bullet or a 2-sentence cheat-sheet blurb fails the reader—no matter how tidy the page looks. Every difficult idea must be given room to breathe and explained in the warm, honest, patient voice of **one human teaching another human at a whiteboard**, while staying broken into clean, readable paragraphs so the layout stays airy.

---

## The 5-Persona Adversarial Review Panel

Every module is audited by **five independent, read-only reviewer subagents** launched in parallel before any edits are made. Separating reviewers from the author eliminates "checklist blindness" and forces real tension between warmth, clarity, rigor, practical utility, and visual polish.

### Persona 1: The Human (`human-mentor`) — *Voice, Warmth & Teaching Depth*
- **Role:** A thoughtful, sharp human teacher explaining a genuinely tricky idea to a peer at a whiteboard.
- **What to Hunt Down:**
  - Dry, robotic, or telegraphic "AI summary / flashcard" prose (*"Observe that..."*, *"It follows immediately..."*, sterile textbook definitions).
  - **1-sentence hand-waves of hard ideas:** Any non-trivial intuition compressed into 1–2 sentences where a real person would need 3–5 conversational paragraphs, a failed first attempt, and a *"pause—why did that actually work?"* moment.
  - **Box assembly-line fatigue:** Sections that jump mechanically `formulabox` $\to$ `watchoutbox` $\to$ `tryitbox` with no narrative bridge connecting *why* we are moving from idea A to idea B.
  - Lack of pedagogical honesty: never admitting when a trick looks weird or unintuitive at first, or what mental model actually sticks a month later.
- **Standard to Enforce:** Warm, conversational, human-to-human prose that respects the reader's intelligence, gives hard concepts real space to land, and builds genuine *"oh, THAT'S why!"* understanding—still broken into airy 4–5 line paragraphs so it never turns into a wall of text.

### Persona 2: The Naive Reader (`naive-reader`) — *Zero-Assumed-Math Programmer*
- **Role:** A capable C++ programmer who does not remember ~90% of school/university math and reads line-by-line without letting anything slide.
- **What to Hunt Down:**
  - Unexplained or lightly hand-waved jargon (`$\mathbb{F}_2$`, *ring*, *monoid*, *bijection*, *orthogonal*, *Lagrange's Theorem*, `iff`, etc.).
  - **Cognitive dissonance:** Places where a later proof seemingly contradicts an earlier warning without bridging the gap (e.g., *"cancel $4!$ from both sides"* two pages after *"never divide under modulo"*).
  - **Skipped algebra ("magic `=`"):** Transitions missing 2–3 elementary steps or a tiny sanity-check on $n = 2, 3$.
  - **Prose-to-Code disconnects:** Teaching Algorithm A on paper in Sections 2–4 while Section 5 implements Algorithm B with no worked bridge (e.g., recursive back-substitution on paper vs. iterative `std::exchange` in code; orthogonal-switch CRT on paper vs. pairwise merging in code).
  - Trivial filler worked examples that waste space instead of walking through a step the reader will actually stumble on.

### Persona 3: The Scholar (`scholar-auditor`) — *Pedantic Mathematician & Proof Auditor*
- **Role:** A rigorous mathematician auditing truth, domain boundaries, preconditions, complexity claims, and completeness.
- **What to Hunt Down:**
  - Hidden preconditions or unstated domain limits ($\gcd(a, m) = 1$, $B \ge \phi(n)$, $n = 0$ or $1$, negative values, empty inputs, non-coprime moduli).
  - Sloppy or inaccurate terminology (e.g., calling orthogonal idempotents merely "orthogonal" without clarifying, or imprecise complexity bounds like claiming $O(k + \log N)$ without justifying why $\sum \log m_i = \log N$).
  - Missing foundational sub-results that leave a chapter mathematically incomplete.
  - Any arithmetic, recurrence, proof step, diagram annotation, or exercise solution error (independently verified in Python).

### Persona 4: The Programmer (`practical-programmer`) — *Problem Solver & C++23 Engineer*
- **Role:** A battle-tested algorithmic problem solver and modern C++23 engineer applying **"The Cold-Problem Test"**.
- **What to Hunt Down:**
  - **Problem-modeling gaps ("The Cold-Problem / Puzzle Test"):** Test the chapter against 2–3 realistic, *disguised* puzzle archetypes for this topic (without ever naming platforms in the `.tex`!). Ask: *"If a reader only had this chapter, could they recognize the disguise, model the problem, and code the solution?"* (Example: Module 02 barely covered residue-class `i % k` bucketing, periodic invariants, non-coprime CRT, linear congruences $ax \equiv b \pmod m$, or $O(N)$ batch inverses.)
  - **C++23 bugs & engineering hazards:** Integer overflow (e.g., `(diff * (*inv)) % mod` for large moduli), signed UB (`INT64_MIN` negation, shifts), inconsistent helper styles within the same chapter, missing guards, non-idiomatic C++23.
  - Weak or mechanical exercises that only test plugging into formulas instead of building real transfer and debugging instincts.
  - Missing cross-links or signal rows in `learning_materials/00.problem_solving_guide.tex`.

### Persona 5: The Visual & Skill Editor (`visual-skill-editor`) — *Book Designer & `SKILL.md` Guardian*
- **Role:** A book layout editor and strict compliance auditor reviewing **both** `.tex` source and **rendered PDF PNG pages**.
- **What to Hunt Down:**
  - Any regression against the existing visual identity (canonical preamble, typography, print-first rules, color palette, 10-section structure, platform-agnostic rule, Clean Directory Policy).
  - Layout flaws caused by expansions: box fatigue (too many consecutive `tcolorbox`es), awkward orphan headings, half-empty pages, cramped tables, margin bleeds, or TikZ label collisions.
  - **Paragraph rhythm check:** Verify that newly expanded human explanations stay crisp and scannable (4–5 line paragraphs, clear sub-steps, visual anchors) rather than turning into dense walls of text.
  - Broken cross-references (`??`), missing Glossary terms, missing `\idxterm{...}` entries, or out-of-sync Version History rows.

---

## Editorial Charter: Guardrails & Conflict Resolution

When five strong personas review the same chapter, they *will* disagree. The Coordinator Agent must resolve every conflict using these explicit rules:

1. **Short Paragraphs $\neq$ Shallow Explanations (Anti-Compression Rule):**
   The `4–5 line paragraph cap` in `SKILL.md` governs *visual rhythm per paragraph*, **never** the total depth of an explanation. A complex concept should take **as many short, well-paced paragraphs, mini-traces, and examples as a human genuinely needs to understand it**.
2. **Persona Precedence Matrix:**
   - **Mathematical truth, preconditions & edge cases:** *Scholar* wins — then *Human* and *Naive Reader* shape how it is taught so it stays warm and clear.
   - **Voice, warmth, narrative transitions & depth of explanation:** *Human* wins — *Visual Editor* ensures it stays cleanly formatted across pages.
   - **Jargon definitions, zero-assumed-math pacing & explicit algebra steps:** *Naive Reader* wins.
   - **Real-world problem-modeling coverage, C++23 safety & code idioms:** *Programmer* wins.
   - **Visual preservation, layout cleanliness & `SKILL.md` compliance:** *Visual & Skill Editor* wins.
3. **Prose-to-Code Parity (Strict):**
   Never teach Algorithm A in Sections 2–4 and silently implement Algorithm B in Section 5. Either explain and trace the exact algorithm implemented in C++23, or include an explicit bridge subsection + hand-trace showing how the paper method transforms step-by-step into the code.
4. **Earned Depth (No Unmotivated Bloat):**
   Every `[EXPANSION]` must earn its page budget by closing either (a) a real comprehension/dryness gap flagged by *Human*/*Naive*, (b) a real problem-modeling gap exposed by the *Programmer*'s Cold-Problem Test, or (c) a genuine mathematical gap flagged by *Scholar*. Never pad with obscure trivia that does not help solve problems or build understanding.
5. **Preserve What Works:**
   Do not change the canonical preamble, color palette, or 10-section layout. Expand *inside* the proven structure (and add clean subsections/diagrams where genuinely helpful).
6. **Cross-Module Referencing (Connected Book, Not Isolated Islands):**
   Modules do not have to be completely self-contained. When a topic naturally relies on deeper material from another module, give the quick intuitive recap needed in-place so the reader is not stranded, and reference the dedicated module cleanly with `\modlink{mXX}{Module~XX}` rather than duplicating an entire chapter.
7. **Zero Interactivity Wording (Strict — Print-Native Prose Only):**
   Treat *any* wording in a `.tex` file that suggests digital interactivity (*"click"*, *"click to jump"*, *"clickable"*, *"tap"*, *"hover"*, *"interactive"*, *"Alt+Left"*, etc.) as a **`[BLOCKER]`**. Links (`\modlink`, `Answer: p. XX`) work silently in digital PDF viewers, but every rendered sentence must read 100% naturally when printed on paper.
8. **Back-of-Book Concept Index Hygiene (`\idxterm{...}`):**
   Every edit or expansion must audit and update the module's `\idxterm{...}` entries so every newly added or renamed concept, algorithm, theorem, or pattern is reflected in `complete_study_guide.pdf`'s Alphabetical Concept Index.

---

## Standardized Reviewer Output Schema

Every reviewer subagent must return findings strictly categorized into these four buckets—no vague praise, no generic advice:

```markdown
## Reviewer Report: <Persona Name> — <Module File>

### [BLOCKER] (Must Fix — Bugs, Contradictions, Severe Confusion, Policy/Visual Breaks)
- **Location:** Line X–Y (or PDF Page P)
- **Issue:** Exact concrete defect.
- **Concrete Fix:** Specific correction or rewrite direction.

### [MAJOR] (Must Fix — Dry 1-Sentence Hand-Waves, Prose/Code Mismatch, Missing Key Pattern, Unexplained Jargon)
- **Location:** Line X–Y (or PDF Page P)
- **Issue:** Why a reader gets stuck or misses the insight.
- **Concrete Fix:** Specific conversational buildup, trace, or pattern to add.

### [EXPANSION] (Targeted Additions That Earn Their Space)
- **Location:** Section X.Y (or New Subsection)
- **Proposal:** Exact concept/example/diagram/idiom to add.
- **Justification:** Concrete comprehension or Cold-Problem Test payoff.

### [MINOR] (Voice Polish, Transitions, Tightening)
- **Location:** Line X–Y
- **Suggestion:** Short actionable improvement.
```

---

## Copy-Pasteable Subagent Prompt Templates

Launch all 5 reviewers in parallel using read-only subagents (`research` or dedicated read-only `define_subagent` roles) during **Stage 1** of every module session. Substitute `<MODULE_PATH>` and `<SCRATCH_PNG_DIR>`.

### Template 1: The Human (`human-mentor`)
> You are **The Human**—a warm, lucid, experienced human mentor reviewing `<MODULE_PATH>` as if you were sitting next to a friend at a whiteboard teaching them this topic for real. Read `.agents/skills/learning-materials/SKILL.md` and the entire `<MODULE_PATH>` carefully. Do NOT edit any files.
>
> Your sole mission is to ruthlessly flag every place where the chapter feels **dry, robotic, textbook-stiff, or artificially compressed**. Specifically:
> 1. Flag every non-trivial concept that is hand-waved in 1–2 sentences where a human actually needs a patient multi-paragraph walkthrough, a "let's pause and check why this works" moment, or a failed naive attempt first.
> 2. Flag mechanical transitions (stacked boxes with no human thread connecting one idea to the next).
> 3. Flag moments where the text pretends a bizarre trick is "obvious" instead of acknowledging why it feels strange at first and building a sticky mental model.
> 4. Propose concrete human-to-human rewrites/expansions (while respecting crisp 4–5 line visual paragraphs so we preserve clean layout).
>
> Return your audit using the Standardized Reviewer Output Schema (`[BLOCKER]`, `[MAJOR]`, `[EXPANSION]`, `[MINOR]`).

### Template 2: The Naive Reader (`naive-reader`)
> You are **The Naive Reader**—a capable C++ programmer who remembers almost none (~10%) of formal school/university math. Read `.agents/skills/learning-materials/SKILL.md` and `<MODULE_PATH>` line-by-line from start to finish. Do NOT edit any files.
>
> Flag every single place where a real learner would stop and say *"Wait, what? Where did that come from?"*:
> 1. Unexplained mathematical jargon, symbols, or theorem names dropped before a plain-English definition + tiny concrete example.
> 2. Cognitive dissonance or apparent contradictions between sections (e.g., cancelling factors right after being told division is illegal).
> 3. Skipped algebra steps ("magic `=`") lacking intermediate steps or a numeric sanity check on $n = 2, 3$.
> 4. **Prose-to-Code disconnects:** Places where Sections 2–4 teach one algorithm on paper while Section 5 codes a different variant with no worked bridge.
> 5. Weak/trivial worked examples that should be replaced with examples teaching genuinely tricky steps.
>
> Return your audit using the Standardized Reviewer Output Schema.

### Template 3: The Scholar (`scholar-auditor`)
> You are **The Scholar**—a pedantic mathematician and algorithms professor auditing `<MODULE_PATH>` for absolute truth, precision, and mathematical completeness. Read `.agents/skills/learning-materials/SKILL.md` and `<MODULE_PATH>` thoroughly. Do NOT edit any files.
>
> Audit and flag:
> 1. Every formula, theorem, proof sketch, worked calculation, diagram label, and exercise solution for factual accuracy and unstated preconditions (edge cases like $0, 1$, negatives, non-coprime inputs, degenerate inputs, strict vs. non-strict inequalities).
> 2. Every complexity bound—verify it is both accurate and *justified* in prose.
> 3. Sloppy terminology or hand-waved generalizations.
> 4. Foundational sub-topics or generalizations whose absence leaves the chapter mathematically incomplete.
>
> Return your audit using the Standardized Reviewer Output Schema.

### Template 4: The Programmer (`practical-programmer`)
> You are **The Programmer**—a battle-tested algorithmic problem solver and modern C++23 engineer auditing `<MODULE_PATH>` alongside `learning_materials/00.problem_solving_guide.tex`. Do NOT edit any files.
>
> Audit and flag:
> 1. **The Cold-Problem Test:** Mentally test this chapter against 3 realistic, *disguised* puzzle archetypes belonging to this domain (keep all prose platform-agnostic!). Where does the chapter fail to equip a reader to recognize the disguise, model the problem, and code a clean solution?
> 2. Missing high-leverage algorithmic patterns, idioms, or generalizations practitioners rely on.
> 3. Every C++23 listing for overflow hazards, signed UB, bounds/edge-case bugs, compiler warnings, inconsistent conventions across listings, and missing explanatory comments.
> 4. Exercises that are too mechanical/textbook-ish instead of building real debugging, twisting, and cold-start triage instincts.
> 5. Any new signals or patterns that should also be synced into `learning_materials/00.problem_solving_guide.tex`.
>
> Return your audit using the Standardized Reviewer Output Schema.

### Template 5: The Visual & Skill Editor (`visual-skill-editor`)
> You are **The Visual & Skill Editor**—a book designer and strict `.agents/skills/learning-materials/SKILL.md` guardian. Read `.agents/skills/learning-materials/SKILL.md`, `<MODULE_PATH>`, and inspect the rendered PDF PNG pages in `<SCRATCH_PNG_DIR>`. Do NOT edit any files.
>
> Your goal is to **preserve the existing visual excellence** while catching layout and compliance issues:
> 1. Audit every rendered page for box fatigue (stacked boxes without breathing room), awkward page breaks, orphan headings, half-empty pages, cramped tables, margin bleeds, or TikZ/forest diagram collisions.
> 2. Verify 100% compliance with `SKILL.md`: canonical preamble, print-first rules, **strict zero-interactivity wording** (flag any *"click"*, *"clickable"*, *"tap"*, *"interactive"*, etc. in `.tex` prose as a `[BLOCKER]`), 10-section structure, platform-agnostic rule, Clean Directory Policy, Glossary completeness, up-to-date `\idxterm{...}` coverage for every key concept, clean cross-module `\modlink` usage, and 4–5 line visual paragraph rhythm.
> 3. Note layout constraints the author must respect when expanding content (e.g., where to break subsections or split figures so expansions improve—never hurt—visual polish).
>
> Return your audit using the Standardized Reviewer Output Schema.

---

## Per-Module Execution Pipeline (Strict 1 Module per Session)

Never batch multiple modules in a single session—batching is what caused shallow compression in earlier passes. Execute one module cleanly through all four stages:

### Pre-Flight
1. Confirm you are on a dedicated feature branch off the active learning branch (never commit unfinished work directly to `master`).
2. Read `.agents/skills/learning-materials/SKILL.md` and check the **Progress Matrix** below for the next unchecked module.
3. Verify Clean Directory Policy (`python3 learning_materials/verify_learning_materials.py --strict-dir learning_materials/XX.<topic>.tex`).

### Stage 1: Blind Parallel Review (5 Read-Only Subagents)
1. Render the module's current PDF pages (all diagram pages + representative prose/code/table/exercise pages—or full chapter if $\le 30$ pages) into `<external_scratch_dir>` using `verify_learning_materials.py --pdf --render-diagrams <external_scratch_dir>` and `pdftoppm -png -r 150`.
2. Launch all **5 reviewer subagents in parallel** using the templates above. Wait for all 5 reports.

### Stage 2: Editorial Triage & Revision Brief (Coordinator)
1. Synthesize and deduplicate all 5 reports into a concrete Revision Brief (kept in scratch/conversation, never inside `learning_materials/`).
2. Apply the **Editorial Charter & Precedence Matrix**:
   - Every `[BLOCKER]` and `[MAJOR]` **must** be accepted and resolved (or explicitly rebutted with proof if factually mistaken).
   - Select `[EXPANSION]` proposals that genuinely close comprehension, dryness, or Cold-Problem gaps.
   - Check prose-to-code parity across Sections 2–5.

### Stage 3: Authoring, Expansion & Cross-Guide Sync
1. Rewrite and expand `learning_materials/XX.<topic>.tex` following the Revision Brief:
   - Write in warm, patient, human-to-human whiteboard voice—never rush a hard concept.
   - Keep visual rhythm crisp (short 4–5 line paragraphs, clear narrative transitions between boxes, preserved styling).
   - Upgrade weak/trivial worked examples and exercises where flagged.
   - Fix all C++23 edge-case/overflow issues and ensure 100% prose-to-code parity.
   - Add or refine TikZ/`forest` diagrams where a visual genuinely unlocks intuition (never add clutter).
2. Audit and update `\idxterm{...}` tags for every newly added, expanded, or renamed concept so the back-of-book Alphabetical Concept Index in `complete_study_guide.pdf` stays complete; sync any newly added patterns, signals, complexity rows, or glossary entries into `learning_materials/00.problem_solving_guide.tex`; and verify zero interactivity wording exists anywhere in the `.tex` source.
3. Append one concise `YYYY-MM-DD` row to the module's **Version History** (and `00.problem_solving_guide.tex` if synced).

### Stage 4: Hard Verification, Visual Audit & Delta Sign-Off
1. **Automated Hygiene, C++23 & LaTeX Build Gate:**
   ```bash
   python3 learning_materials/verify_learning_materials.py learning_materials/XX.<topic>.tex --strict-dir --cpp --pdf --render-diagrams <external_scratch_dir>
   ```
   Confirm **0 errors, 0 warnings, and 0 unresolved `??` references**.
2. **Independent Python Math Audit:** Write a temporary verification script in `<external_scratch_dir>` to independently compute and check every new/edited numerical example, trace, formula sanity check, and exercise solution. Delete the scratch script afterward.
3. **Visual Inspection Gate:** Render every newly added or significantly modified page to `<external_scratch_dir>` via `pdftoppm -png -r 150` (or `--pages ...`), visually inspect the PNGs for layout polish, page breaks, box spacing, and diagram readability, fix any glitches, and **delete all temporary PNGs immediately**.
4. **Adversarial Delta Sign-Off (Mandatory):** Run a focused read-only re-check of the **revised sections** with **The Human**, **The Naive Reader**, and **The Programmer** asking: *"Did every accepted `[BLOCKER]`/`[MAJOR]` genuinely land cleanly? Does it now read like a human teaching another human? Were any new gaps or bugs introduced?"* Fix any remaining `[BLOCKER]`/`[MAJOR]` items before finishing.
5. **Update Tracker & Commit:** Check off the module in the **Progress Matrix** below and make one clean, descriptive commit.

---

## Phased Rollout Schedule

### Phase E0: Skill Alignment (Before Pilot)
- [x] **E0.1 Align `.agents/skills/learning-materials/SKILL.md` with This Plan:** *(Completed 2026-12-07)*
  - [x] Clarified in **Pedagogical Writing Style** that the `4–5 line paragraph cap` is strictly a *visual formatting rule per paragraph*, **not** a cap on explanation depth—complex concepts must receive multi-paragraph, conversational buildup until they genuinely click.
  - [x] Codified the **"Human Explaining to Another Human"** voice rule (warm whiteboard mentorship, honest acknowledgment of weird/hard steps, narrative bridges between boxes, zero dry 1-sentence hand-waves).
  - [x] Codified the **Prose-to-Code Parity Rule**, **The Cold-Problem Test**, **Independent Python Math Verification**, and the **5-Persona Adversarial Review** standard, and extracted the canonical LaTeX template cleanly to `.agents/skills/learning-materials/references/canonical_preamble.tex`.
  - [x] Fixed all internal contradictions (exercise counts, `0.85in` margins / canonical RGB palette, `\idxterm`/`\modlink`/`\Needspace`, Front Matter + Sections 1–9 + Back Matter numbering, compendium integration, and active plan pointers).

### Phase E1: Gold-Standard Pilot — `02.modular_arithmetic.tex` (HARD STOP for User Review)
- [ ] **E1.1 Run Full 5-Persona Review & Expansion on `learning_materials/02.modular_arithmetic.tex`:**
  - Pre-seeded audit leads to verify alongside fresh 5-persona findings:
    - *Human / Warmth:* Replace dry, compressed blurbs with conversational whiteboard walkthroughs and smooth narrative transitions between sections and boxes.
    - *Naive Reader:* Resolve the Fermat "cancel $4!$" vs. "never divide under modulo" contradiction + prove intuitively why coprime multiplication shuffles $\{1, \dots, p-1\}$ with no collisions; explain $\mathbb{F}_2$, *Lagrange's Theorem*, *multiplicative order*, and *orthogonal idempotents* cleanly (or strip gratuitous jargon); replace trivial Worked Example 1 (*"100 hours from 3:00"*) with a high-value trace; bridge paper back-substitution $\to$ iterative `ext_gcd` table and orthogonal-switch CRT $\to$ pairwise `solve_crt`.
    - *Programmer / Cold-Problem Test:* Add practical problem-modeling coverage for **residue-class partitioning (`i % k` bucketing & modular periodicity / invariants)**, **non-coprime CRT**, **linear congruences $ax \equiv b \pmod m$**, and **$O(N)$ batch modular inverses**; fix `solve_crt` multiplication overflow hazard (`diff * (*inv)`) and `ext_gcd(INT64_MIN)` UB; align `Modular::inv()` with `ext_gcd`.
    - *Scholar:* Give clear intuition for Generalized Euler's Theorem ($B \ge \phi(n)$ pre-period tail) and justify CRT's $O(k + \log N)$ complexity bound ($\sum \log m_i = \log N$); Python-verify every formula, trace, and exercise.
    - *Visual & Skill Editor:* Preserve canonical visual style, verify clean page breaks and zero box fatigue across all expanded pages, and sync new patterns into `00.problem_solving_guide.tex`.
- [ ] **E1.2 HARD STOP — User PDF Review & Rubric Calibration:**
  - Pause after `02.modular_arithmetic.pdf` is built and verified.
  - Present the before/after summary and let the user read the PDF to confirm the **"human-to-human" voice, depth, and visual preservation** hit the mark.
  - Adjust any persona prompts or charter rules based on user feedback **before** starting Phase E2.

### Phase E2: High-Density Math & Core Algorithmic Foundations (1 Module / Session)
- [ ] **E2.1** `learning_materials/01.combinatorics_permutations.tex`
- [ ] **E2.2** `learning_materials/03.number_theory.tex`
- [ ] **E2.3** `learning_materials/04.sequences_and_series.tex`
- [ ] **E2.4** `learning_materials/05.recursion_and_backtracking.tex`
- [ ] **E2.5** `learning_materials/06.dynamic_programming.tex`

### Phase E3: Core Problem-Solving Workhorses (1 Module / Session)
- [ ] **E3.1** `learning_materials/07.graph_algorithms.tex`
- [ ] **E3.2** `learning_materials/08.binary_search.tex`
- [ ] **E3.3** `learning_materials/09.string_algorithms.tex`
- [ ] **E3.4** `learning_materials/10.greedy_algorithms.tex`
- [ ] **E3.5** `learning_materials/11.monotonic_stacks_and_queues.tex`
- [ ] **E3.6** `learning_materials/13.two_pointers_and_sliding_window.tex`

### Phase E4: Specialized Structures, Bits & Geometry (1 Module / Session)
- [ ] **E4.1** `learning_materials/12.bit_manipulation_and_bitmasks.tex`
- [ ] **E4.2** `learning_materials/14.heaps_and_priority_queues.tex`
- [ ] **E4.3** `learning_materials/15.trees_and_bsts.tex`
- [ ] **E4.4** `learning_materials/16.fenwick_and_segment_trees.tex`
- [ ] **E4.5** `learning_materials/17.computational_geometry.tex`

### Phase E5: Meta Guides & Full Compendium Finalization
- [ ] **E5.1** `learning_materials/00.cpp_reference.tex` (5-persona pass focusing on human explanations of *why* modern C++23 idioms/pitfalls work, UB traps, and visual rhythm).
- [ ] **E5.2** `learning_materials/00.problem_solving_guide.tex` (**Full 5-Persona Editorial Review & Post-Phase-4 Rule Alignment** — Phase 4 was completed before the new rules in this plan were established!):
  - Run the complete 5-persona audit across the entire Problem-Solving Decision Guide (including the Phase 4 4-Step Triage Funnel, Input-Shape Router, Yes/No Goal Ladders, False Friends table, Worked Triage Walkthroughs, Symptom-First Signal Index, and Triage Drills).
  - **Pre-seeded `[BLOCKER]` — Strip all interactivity wording for print-native prose:** Remove every mention of *"clickable"*, *"click straight into"*, and *"CLICKABLE CANDIDATE MODULES"* (spotted around lines 220, 256, 284, 357, 364, 443, 652, 949) while keeping silent `\modlink{mXX}{...}` macros intact underneath.
  - Apply the **"Human Explaining to Another Human"** warmth & clarity pass, cross-module `\modlink` check, `\idxterm{...}` Concept Index audit, and final sync of all newly expanded module patterns, signals, and complexity rows from Phases E1–E4.
- [ ] **E5.3 Full Compendium Rebuild & Final Audit:**
  - Strip any interactivity wording from `learning_materials/complete_study_guide.tex` (e.g., cover/roadmap/index captions mentioning "clickable in digital PDF viewers") so the entire unified book reads 100% print-native.
  - Run `python3 learning_materials/verify_learning_materials.py --all --book --strict-dir --cpp --pdf` (0 errors, 0 warnings, 0 unresolved `??`).
  - Visually inspect rendered sample pages of `learning_materials/complete_study_guide.pdf` (Cover, Study Roadmap, Master TOC, Alphabetical Concept Index, and spot-checked module openers).
  - Mark this plan complete and hand off cleanly to **Phase 5: Catch2 v3 Blank-Skeleton Katas** in `.agents/plans/learning_materials_v2_upgrades.md`.

---

## Progress Matrix (Live Agent Tracker)

Mark a cell `DONE (YYYY-MM-DD)` **only** after passing all four stages (5-Persona Audit, Rewrite + Python Math Audit, Visual Inspection, and Adversarial Delta Sign-Off).

| Deliverable | 5-Persona Audit | Rewrite & Math Verify | Visual & Delta Sign-Off | Status |
|---|---|---|---|---|
| **E0.1:** Align `.agents/skills/learning-materials/SKILL.md` | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **E1.1 (Pilot):** `02.modular_arithmetic.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E1.2 (Gate):** User Pilot Review & Prompt Calibration | N/A | N/A | `[ ]` | `[ ]` |
| **E2.1:** `01.combinatorics_permutations.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E2.2:** `03.number_theory.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E2.3:** `04.sequences_and_series.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E2.4:** `05.recursion_and_backtracking.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E2.5:** `06.dynamic_programming.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.1:** `07.graph_algorithms.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.2:** `08.binary_search.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.3:** `09.string_algorithms.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.4:** `10.greedy_algorithms.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.5:** `11.monotonic_stacks_and_queues.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E3.6:** `13.two_pointers_and_sliding_window.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E4.1:** `12.bit_manipulation_and_bitmasks.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E4.2:** `14.heaps_and_priority_queues.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E4.3:** `15.trees_and_bsts.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E4.4:** `16.fenwick_and_segment_trees.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E4.5:** `17.computational_geometry.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E5.1:** `00.cpp_reference.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E5.2:** `00.problem_solving_guide.tex` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **E5.3:** `complete_study_guide.pdf` Final Rebuild & Audit | N/A | `[ ]` | `[ ]` | `[ ]` |
