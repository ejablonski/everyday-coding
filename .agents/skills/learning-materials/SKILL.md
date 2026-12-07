---
name: learning-materials
description: >-
  Use this skill when creating, editing, auditing, or recompiling any
  learning material file in the learning_materials/ directory. This skill
  defines every rule for structure, writing style, diagrams, complete LaTeX
  styling and preamble templates, target audience, tooling assumptions, and the
  master decision index. Always consult this skill before working with learning
  materials.
---

# Learning Materials Skill

This skill governs the creation, organization, styling, and maintenance of all
`.tex` learning material files in `learning_materials/`. Every rule and template
here is completely self-contained.

---

## Portability and Privacy Rules

- **Zero absolute or user-specific paths**: Never hardcode machine-specific,
  user-specific, or absolute paths (such as `C:\...`, `/home/...`, or full paths
  to executables) in any document, script, or skill file. This repository is
  public and portable across platforms (Windows, Linux, macOS).
- All paths referenced in documentation or code must be repository-relative
  (e.g., `learning_materials/`, `.agents/skills/learning-materials/`).
- **Tooling assumptions**: Assume standard development tools (`pdflatex` from
  TeX Live / MacTeX / MikTeX, `python`, etc.) are installed and accessible via
  the system `PATH`.
- If a required tool is missing, fails to run, or is not in `PATH`, the agent
  must **prompt the user** to install or expose the tool, or ask for suitable
  alternatives, rather than guessing arbitrary machine paths or failing silently.

---

## Clean Directory Policy (Human-Facing Content Only)

The `learning_materials/` directory must remain completely clean and uncluttered at all times. It is strictly reserved for human-facing learning material documents.

- **Only human-facing files (plus the verification tool) are permitted in `learning_materials/`**:
  - LaTeX monograph source documents (`XX.<topic>.tex`).
  - Compiled PDF monographs (`XX.<topic>.pdf`).
  - The central master decision guide (`00.problem_solving_guide.tex` and `00.problem_solving_guide.pdf`).
  - The unified master book wrapper (`complete_study_guide.tex` and `complete_study_guide.pdf`).
  - The automated verification script (`verify_learning_materials.py`).
- **Strictly forbidden in `learning_materials/`**:
  - **Build artifacts**: Any LaTeX auxiliary files (`.aux`, `.log`, `.out`, `.toc`, `.synctex.gz`, `.fls`, `.fdb_latexmk`, etc.).
  - **Scratch directories**: Any `scratch/`, `tmp/`, `.cache/`, or other temporary working folders.
  - **Intermediate or generator scripts**: Python generation scripts (`generate_*.py`, `rewrite.py`, `refactor.py`), shell scripts, temporary text dumps, or scraps (only `verify_learning_materials.py` is permitted).
  - **Any file not directly intended for human reading**: Meta files, internal notes, or partial drafts.
- **Handling temporary scripts and scratch work**:
  - All scratch files, helper scripts, or temporary tools used by an agent must be kept in the agent's external scratch directory outside the workspace (e.g., in the agent scratch/artifact directory), **never** inside `learning_materials/`.
  - If any build or intermediate file is created anywhere in or near `learning_materials/`, the agent must delete it immediately before completing the turn.
  - A human inspecting `learning_materials/` must see only clean, ready-to-read materials.

---

## File Naming and Number Prefix Convention

Every `.tex` and `.pdf` file in `learning_materials/` must carry a two-digit numerical prefix (`XX.`) corresponding to its chapter number in the Master Problem-Solving Decision Guide (`00.problem_solving_guide.tex`):

- **`00.` — Core Tooling and Meta Guides**:
  - `00.problem_solving_guide.tex` / `.pdf` — Central master decision guide and index.
  - `00.cpp_reference.tex` / `.pdf` — Modern C++ reference and idiom guide.
- **`01.` onwards — Topic Modules**:
  Each domain monograph receives a sequential two-digit prefix matching its chapter / registry number in `00.problem_solving_guide.tex`:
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
- **Rules**:
  - Source `.tex` and compiled `.pdf` files must always share the exact same prefix and basename.
  - When creating a new module, its number prefix is assigned according to the next available sequential slot in the Module Registry of `00.problem_solving_guide.tex`.
  - Prefix changes or file renames are organizational operations and do not require a Version History entry.

---

## Target Audience

Every document is written for a reader who:

- **Is a programmer first** — comfortable with modern C++, functions, loops,
  basic recursion, pointers/references, and standard containers (`std::vector`,
  `std::string`). Code analogies are intuitive and strongly encouraged.
- **Treats formal math as a blank slate** — the reader does **not** remember
  ~90% of school/university mathematics (algebraic identities, summation
  manipulations, set theory, combinatorics terms, number theory theorems,
  linear algebra jargon). Never assume prior familiarity with a named concept
  or expect the reader to mentally bridge a skipped algebra step.
- **Learns by seeing concrete tiny examples and doing by hand** — values clear
  plain-English explanations, small hand-listed cases ($n = 2, 3, 4$), and
  visual traces before general formulas.
- **Welcomes real terminology when it is actually taught** — do not avoid real
  mathematical names (e.g., *Catalan numbers*, *Stirling numbers*, *bijection*,
  *monoid*, *barycentric coordinates*), and do not treat them as intimidating;
  simply never drop an alien term without explaining clearly what it means in
  plain English and grounding it in a concrete example first.

---

## Print-First & Screen-Friendly Rule (Strict)

Every learning material must work equally well **when printed on paper** and **when read on screen**:

- **No web-only navigation cues**: Never rely on clickable links such as `[Check Answer]` as the primary way to navigate. Instead, number every exercise (`Exercise 1`, `Exercise 2`, ...) with a crisp mode pill and a quiet printed page reference (`Answer: p.~\pageref*{sol:exN}` in muted gray).
- **Compact prompts (no wasted write-in space)**: Do NOT include blank dotted lines or empty fill-in grids inside exercise boxes—readers work on their own notebook or scratch paper, keeping the guide dense, clean, and printable.
- **Per-section page breaks**: Every major `\section` (and unnumbered back-matter sections like the Practice Sheet, Solutions, and Version History) starts on a fresh page (`\renewcommand{\sectionbreak}{\clearpage}` right after `\tableofcontents`) with running headers and `Page N` footers (`fancyhdr`).
- **Keep short cards intact**: Callout, formula, warning, and exercise boxes must NOT split awkwardly across page boundaries (omit `breakable` on short boxes).
- **Grayscale-safe color harmony**: Use cohesive, muted semantic colors (dark high-contrast text, soft `3%–14%` fills, thick left accent bars, and distinct line styles solid vs. dashed) so pages stay crisp even on a black-and-white laser printer.

---

## Pedagogical Writing Style ("Zero Unanswered 'But Why?'", De-Alienating Math, Anti-Wall-of-Text)

Every guide must actively build intuition rather than presenting formulas or algorithms out of thin air, while remaining crisp, colorful, and scannable:

1. **The 4-Beat "Origin Story" with Semantic Lead-In Labels (For Every Major Algorithm / Technique)**:
   - Use colored lead-in macros (`\painbeat`, `\ahabeat`, `\examplebeat`, and `watchoutbox`) so readers instantly see the narrative arc instead of uniform black paragraphs:
     - **The Problem** (`\painbeat`, amber): What breaks or scales poorly with the obvious brute-force idea?
     - **The "Aha!" Insight** (`\ahabeat`, teal): What structural property, symmetry, or invariant makes the shortcut possible?
     - **Mini-Example First** (`\examplebeat`, blue): Walk through a tiny 3-to-5-element numerical case *before* writing any general formula so every symbol maps to concrete numbers.
     - **When It Breaks** (`watchoutbox`, amber): One sharp counterexample proving why a precondition matters.
2. **De-Alienating Equations & Symbols (`formulabox` + Plain-English Prose)**:
   - Wrap key equations in a `\begin{formulabox}` that pairs the formula immediately with a **"Read this as:"** plain-English translation.
   - Avoid unnecessary formal math notation in prose (prefer plain English words and concrete arrays like `[1, 3, 5, 8]` over dense symbols like `$\forall$`, `$\not<$`, or `$\langle s_0, \dots \rangle$`).
3. **Local Symbol Mini-Tables (`notationbox`)**:
   - Keep the complete Glossary in Section 8, **and** place a clean borderless-vertical `booktabs` `\begin{notationbox}` right at the start of any subsection that introduces 2+ domain symbols.
4. **High-Leverage Pen-and-Paper Suite (`tryitbox` + Practice Sheet + Trap Diagnostics)**:
   - Combine **6–8 compact inline micro-drills** (placed right after key concepts) with a dedicated **End-of-Chapter Practice Sheet** (**5–6 mixed cold-start drills** with zero subsection hints, placed on its own fresh page right before Solutions).
   - Rotate systematically across **6 Thinking Modes**, displayed as a colored pill in every `tryitbox` header (`\begin{tryitbox}{<Mode>}{<Short Title>}{<id>}`):
     1. **`Trace`** — Short 4–6 element hand-trace focused on the key invariant transition.
     2. **`Debug`** — Spot a subtle bug in a 3–6 line snippet or construct the smallest breaking counterexample.
     3. **`Twist`** — Modify an existing template for a slight requirement change (e.g., max → min, linear → circular).
     4. **`Edge Cases`** — Stress-test on classic killers (`all equal`, `strictly sorted`, `k = 1`, `empty/zero`).
     5. **`Triage`** — Cold-start tool selection on 2–3 disguised problem statements without giveaway keywords.
     6. **`Derive`** — Compute tiny cases ($n = 1 \dots 4$) by hand to discover a formula, recurrence, or complexity bound.
   - **Zero inline spoilers & 1-line diagnostic traps**: Place concise solutions (`\label{sol:<id>}`) in **Solutions to Pen-and-Paper Exercises**, and end every solution with a 1-line `\trapnote{...}` (**Common trap:**) diagnosing the most frequent mistake so printed readers can self-debug immediately.
5. **Anti-Wall-of-Text Discipline**:
   - **Paragraph cap**: Keep prose paragraphs to **4–5 lines (~60–80 words)** maximum. Break longer explanations into numbered steps, colored `\invariantbeat{...}` one-liners, compact `Naive vs. Shortcut` tables, or diagrams.
6. **Self-Contained Math & Mentoring Standard**:
   - **Explain alien terms before using them**: Real mathematical vocabulary (*bijection*, *Stirling numbers*, *Catalan numbers*, *coprime*, *monoid*, *barycentric*, *collinear*, *singleton*, `iff`, etc.) is completely fine to teach—just never drop a term as if the reader already knows it. Define it in plain English on first use in that subsection (e.g., *"a **bijection** (a perfect 1-to-1 pairing where every item on the left matches exactly one item on the right, with nothing left over)"*).
   - **Concrete hand-list before general formulas**: When introducing a named sequence, counting rule, or algebraic structure, start with a small concrete case ($n = 2$ or $3$) using everyday objects (`Alice, Bob, Carol`, the 5 valid strings of 3 parentheses, 3 grid pixels) and list the cases out by hand so the general formula feels obvious rather than pulled from thin air.
   - **Show intermediate algebra steps**: When equating two non-obvious algebraic forms (e.g., $\binom{2n}{n} - \binom{2n}{n-1} = \frac{1}{n+1}\binom{2n}{n}$ or a closed-form summation), show the 2–3 middle high-school steps (expanding, factoring, cancelling) and sanity-check on a tiny number ($n = 3$).
   - **No "drive-by" subsections**: Never compress a concept into a 2-sentence definition + bare recurrence with no concrete example. Give every concept enough room to explain what it is on a tiny input, why it matters in programming, how to compute it, and what common pitfall to watch for.
   - **Dedicated Onboarding ("Before You Start: Basics & Stuff to Know")**: Open every topic module with a breakable `prereqbox` right after `\tableofcontents` (and before Section 1) covering all prerequisite math, notation, and foundational intuition that the chapter relies on. **Make it as long as the topic genuinely needs**—never artificially cap it at a few lines if a math-heavy module needs half a page or two pages to build a solid floor.

---

## Mandatory Document Structure

Ten core sections strictly in this order (with every `\section` from Section 1 onward starting on a fresh page), followed by three unnumbered back-matter sections:

1. **Title Banner, "What You'll Learn" (`overviewbox`) & "Before You Start: Basics & Stuff to Know" (`prereqbox`)** — Modern tinted title banner (no academic `\begin{abstract}` or "Technical Monograph" framing) followed by a friendly 3–5 sentence `overviewbox`, then `\tableofcontents`, then a breakable `prereqbox` ("Before You Start: Basics & Stuff to Know") covering every prerequisite math/notation/conceptual building block the module uses (**as long as genuinely needed**, with concrete numerical examples, code analogies, and helpful prior module links).
2. **Foundations / Core Concepts** — Start from absolute zero. Concepts in
   increasing complexity. Every concept has a concrete real-world or programming
   analogy.
3. **Main Topic Sections** — Sub-topics in logical order. Every subsection
   opens with a local `notationbox` when introducing 2+ symbols, uses the 4-beat
   Origin Story + `formulabox` / `watchoutbox`, contains a worked step-by-step
   example, and ends with a compact `tryitbox`.
4. **Key Algorithmic Patterns** — Why naive/brute-force fails → what the
   efficient technique is (plain English first) → visual diagrams and traces on small inputs.
5. **Worked Examples** — 4–6 distinct examples covering different techniques.
   Every step numbered and explained so it can be reproduced on paper.
6. **C++ Implementations** — Modern C++23, `std::ranges`/`std::views` where
   clarifying, `[[nodiscard]]`, `constexpr`, `noexcept` where appropriate. No
   `using namespace std;`. Plain-English conceptual explanation *before* every
   non-trivial algorithm.
7. **Problem Pattern Recognition** — Three-step decision process (What does the
   problem ask for? → What is the key constraint? → Is input too large for direct
   solution?) plus a modern `booktabs` 3-column table (`Keywords in the Problem`,
   `Plain English Meaning`, `Tool to Use`).
8. **Summary and Complexity Reference** — Modern `booktabs` 4-column table:
   `Task / Operation`, `Time`, `Space`, `Use When`.
9. **Glossary** — Two subsections: *Core Concepts* and *Mathematical Symbols*.
   Every symbol and domain term used in the document must be defined here.
10. **Further Reading** — Free online resources first (e.g. `cp-algorithms.com`,
    `projecteuler.net`, `artofproblemsolving.com/wiki`, `brilliant.org`), then
    annotated book recommendations with difficulty levels.

### End-of-Chapter Practice Sheet (Required When `tryitbox` Is Used)

Place an unnumbered `\section*{Practice Sheet: Mixed Pen-and-Paper Drills}`
(added to the TOC, starting on a fresh page) immediately **after Further
Reading** and **before Solutions to Pen-and-Paper Exercises**. Include 5–6
compact, mixed cold-start `tryitbox` drills spanning all 6 thinking modes
(`Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`) with zero hints
about which chapter subsection applies, designed to be printed or revisited for
spaced repetition.

### Solutions to Pen-and-Paper Exercises (Required When `tryitbox` Is Used)

Place an unnumbered `\section*{Solutions to Pen-and-Paper Exercises}` (added to
the TOC, starting on a fresh page) immediately **after the Practice Sheet** and
**before Version History**. Each solution uses `\label{sol:<id>}` matching its
exercise's printed `Answer: p.~\pageref*{sol:<id>}`, gives a concise verifiable
check, and closes with a 1-line `\trapnote{...}` (**Common trap:**) explaining
the most likely error.

### Version History (Required Final Section)

Every document ends with a **Version History** section (on its own fresh page),
placed after Solutions to Pen-and-Paper Exercises and before `\end{document}`.
It is an unnumbered section that still appears in the table of contents.

- It is a modern `booktabs` two-column table: **Date** and **Change**.
- Dates use the ISO format `YYYY-MM-DD`.
- Creating the file is itself a change, so every document has at least one row:
  `Document created.`
- Every later edit appends **one new row at the bottom** with the date and a
  short, specific description of what changed. Rows are never edited or removed.
- Keep each description to one line. Say what changed, not why.
- Purely cosmetic rebuilds without changing `.tex` source get no row.

---

## Canonical LaTeX Styling and Preamble

Do not copy from or rely on any individual `.tex` file in the repository. Use
the exact self-contained modern print+screen preamble defined below for every
learning material document (clean sans-serif Helvetica + `sfmath` + `txtt`,
`titlesec` high-contrast banners + per-section page breaks, `tcolorbox` semantic
cards, `booktabs` borderless-vertical tables, and `fancyhdr` running
headers/footers).

```latex
\documentclass[11pt,a4paper]{article}

% --- Core LaTeX Packages ---
\usepackage[utf8]{inputenc}
\usepackage[T1]{fontenc}
\usepackage[scaled=0.95]{helvet}
\renewcommand{\familydefault}{\sfdefault}
\renewcommand{\ttdefault}{txtt}
\usepackage{upquote}
\usepackage[margin=0.85in, headheight=15pt]{geometry}
\usepackage{amsmath,amssymb,amsthm}
\usepackage[helvet]{sfmath}
\usepackage{microtype}
\DisableLigatures{encoding = *, family = tt*}
\usepackage{parskip}
\usepackage{needspace}
\usepackage[table]{xcolor}
\usepackage{booktabs}
\usepackage{tabularx}
\usepackage{xltabular}
\usepackage{enumitem}
\usepackage{fancyhdr}
\usepackage[explicit]{titlesec}
\usepackage[skins,breakable]{tcolorbox}
\usepackage{listings}
\usepackage{hyperref}
\usepackage{graphicx}

% --- Optional Diagram Packages (uncomment when document contains diagrams) ---
% \usepackage{forest}
% \usepackage{tikz}
% \usetikzlibrary{arrows.meta,positioning,decorations.pathreplacing}

% --- Unified Print-Safe Color Palette ---
\definecolor{primaryblue}{RGB}{24, 75, 140}
\definecolor{accentteal}{RGB}{15, 118, 110}
\definecolor{accentamber}{RGB}{180, 83, 9}
\definecolor{accentred}{RGB}{185, 28, 28}
\definecolor{codebg}{RGB}{246, 248, 250}
\definecolor{codeframe}{RGB}{204, 212, 220}
\definecolor{codeink}{RGB}{24, 30, 38}
\definecolor{codekw}{RGB}{126, 34, 206}
\definecolor{codetype}{RGB}{0, 118, 138}
\definecolor{codegreen}{RGB}{22, 138, 66}
\definecolor{codeblue}{RGB}{15, 92, 212}
\definecolor{codestr}{RGB}{194, 65, 12}
\definecolor{codegray}{RGB}{105, 115, 125}

% --- Global Typography & Spacing ---
\linespread{1.08}
\renewcommand{\arraystretch}{1.35}
\setlength{\tabcolsep}{7pt}
\setlist[itemize]{itemsep=3pt, topsep=4pt, leftmargin=1.5em}
\setlist[enumerate]{itemsep=4pt, topsep=4pt, leftmargin=1.6em}

% --- Running Header & Footer (Screen + Print Navigation) ---
\pagestyle{fancy}
\fancyhf{}
\fancyhead[L]{\footnotesize\color{codegray}\textbf{<Document Title>}}
\fancyhead[R]{\footnotesize\color{codegray}\nouppercase{\leftmark}}
\fancyfoot[C]{\footnotesize\color{codegray}Page \thepage}
\renewcommand{\headrulewidth}{0.4pt}
\renewcommand{\headrule}{\hbox to\headwidth{\color{codeframe}\leaders\hrule height \headrulewidth\hfill}}
\renewcommand{\sectionmark}[1]{\markboth{\thesection.\ #1}{}}
\fancypagestyle{plain}{%
    \fancyhf{}%
    \fancyfoot[C]{\footnotesize\color{codegray}Page \thepage}%
    \renewcommand{\headrulewidth}{0pt}%
}

% --- Section & Subsection Styling (High-Contrast + Per-Section Page Breaks) ---
\newcommand{\sectionbreak}{}
\newcommand{\subsectionbreak}{\Needspace*{8\baselineskip}}

\titleformat{\section}[block]
  {\Large\bfseries\color{primaryblue}}
  {}
  {0pt}
  {\colorbox{primaryblue}{\color{white}\bfseries\Large\;\thesection\;}\hspace{0.55em}#1}
  [\vspace{4pt}{\color{primaryblue}\titlerule[1.4pt]}]
\titlespacing*{\section}{0pt}{4pt}{14pt}

\titleformat{name=\section,numberless}[block]
  {\Large\bfseries\color{primaryblue}}
  {}
  {0pt}
  {#1}
  [\vspace{4pt}{\color{primaryblue}\titlerule[1.4pt]}]

\titleformat{\subsection}[block]
  {\large\bfseries\color{primaryblue!90!black}}
  {}
  {0pt}
  {\begin{tcolorbox}[
      enhanced, colback=primaryblue!6, colframe=primaryblue!6,
      borderline west={3.5pt}{0pt}{primaryblue},
      sharp corners=west, arc=2pt,
      left=8pt, right=8pt, top=5pt, bottom=5pt,
      boxsep=0pt, before skip=0pt, after skip=0pt
  ]\large\bfseries\color{primaryblue!90!black}\thesubsection\hspace{0.55em}#1\end{tcolorbox}}
\titlespacing*{\subsection}{0pt}{18pt}{8pt}

\titleformat{name=\subsection,numberless}[block]
  {\normalsize\bfseries\color{accentteal}}
  {}
  {0pt}
  {#1}
  [\vspace{2pt}{\color{accentteal!40}\titlerule[0.7pt]}]
\titlespacing*{\subsection}{0pt}{14pt}{6pt}

% --- Canonical Shared TikZ Styles (uncomment alongside \usepackage{tikz}) ---
% \tikzset{
%     lmbox/.style={draw=codeframe, fill=codebg, thick, rounded corners=2pt, inner sep=4pt, font=\small},
%     lmactive/.style={draw=primaryblue, fill=primaryblue!8, thick, rounded corners=2pt, inner sep=4pt, font=\small\bfseries, text=primaryblue},
%     lmaccepted/.style={draw=codegreen, fill=codegreen!10, thick, rounded corners=2pt, inner sep=4pt, font=\small\bfseries, text=codegreen},
%     lmpruned/.style={draw=red!70!black, fill=red!70!black!6, thick, dashed, rounded corners=2pt, inner sep=4pt, font=\small, text=red!70!black},
%     lmarrow/.style={-{Stealth[length=5pt]}, thick, primaryblue},
%     lmmuted/.style={-{Stealth[length=5pt]}, thick, codegray},
%     lmprunedarrow/.style={-{Stealth[length=5pt]}, thick, dashed, red!70!black}
% }

% --- Hyperref Setup ---
\hypersetup{
    colorlinks=true,
    linkcolor=primaryblue,
    citecolor=primaryblue,
    urlcolor=primaryblue,
    pdftitle={<Document Title>},
    pdfauthor={Antigravity Engineering}
}

% --- Example Environment ---
\theoremstyle{definition}
\newtheorem{example}{Example}[section]

% --- Semantic Narrative Beat Labels & Solution Trap Diagnostic ---
\newcommand{\painbeat}{\textbf{\color{accentamber}The Problem:} }
\newcommand{\ahabeat}{\textbf{\color{accentteal}The ``Aha!'' Insight:} }
\newcommand{\examplebeat}{\textbf{\color{primaryblue}Mini-Example First:} }
\newcommand{\breaksbeat}{\textbf{\color{accentred}When It Breaks:} }
\newcommand{\invariantbeat}[1]{\par\noindent\textbf{\color{accentteal}Loop Invariant (#1):} }
\newcommand{\trapnote}[1]{\par\smallskip\noindent{\footnotesize\textbf{\color{accentamber}Common trap:} #1}}

% --- Modern Overview Card (Replaces Academic Abstract) ---
\newtcolorbox{overviewbox}[1][What You'll Learn]{
    enhanced,
    colback=accentteal!5, colframe=accentteal!25,
    borderline west={3.5pt}{0pt}{accentteal},
    arc=3pt, boxrule=0.5pt,
    left=10pt, right=10pt, top=8pt, bottom=8pt,
    fonttitle=\bfseries\color{accentteal},
    title={#1},
    attach title to upper={\par\vspace{3pt}}
}

% --- Breakable Onboarding Refresher Card (As Long As Needed) ---
\newtcolorbox{prereqbox}[1][Before You Start: Basics \& Stuff to Know]{
    enhanced,
    breakable,
    colback=primaryblue!4, colframe=primaryblue!22,
    borderline west={3.5pt}{0pt}{primaryblue},
    arc=3pt, boxrule=0.5pt,
    left=10pt, right=10pt, top=8pt, bottom=8pt,
    before skip=10pt, after skip=10pt,
    fonttitle=\bfseries\color{primaryblue},
    title={#1},
    attach title to upper={\par\vspace{4pt}}
}

% --- Key Takeaway / Core Rule Box ---
\newtcolorbox{calloutbox}[1]{
    enhanced,
    colback=accentteal!5, colframe=accentteal!25,
    borderline west={3.5pt}{0pt}{accentteal},
    arc=3pt, boxrule=0.5pt,
    left=10pt, right=10pt, top=7pt, bottom=7pt,
    before skip=8pt, after skip=8pt,
    fonttitle=\bfseries\color{accentteal},
    title={#1},
    attach title to upper={\par\vspace{3pt}}
}

% --- Plain-English Formula Card (De-Alienates Math) ---
\newtcolorbox{formulabox}[1][Formula in Plain English]{
    enhanced,
    colback=primaryblue!4, colframe=primaryblue!22,
    borderline west={3.5pt}{0pt}{primaryblue},
    arc=3pt, boxrule=0.5pt,
    left=10pt, right=10pt, top=6pt, bottom=6pt,
    before skip=8pt, after skip=8pt,
    fonttitle=\small\bfseries\color{primaryblue},
    title={#1},
    attach title to upper={\par\vspace{2pt}}
}

% --- Watch-Out / Edge-Case Warning Box ---
\newtcolorbox{watchoutbox}[1][Watch Out --- When It Breaks]{
    enhanced,
    colback=accentamber!6, colframe=accentamber!30,
    borderline west={3.5pt}{0pt}{accentamber},
    arc=3pt, boxrule=0.5pt,
    left=10pt, right=10pt, top=7pt, bottom=7pt,
    before skip=8pt, after skip=8pt,
    fonttitle=\bfseries\color{accentamber},
    title={#1},
    attach title to upper={\par\vspace{3pt}}
}

% --- Local Symbol Mini-Table Environment (Modern Booktabs, Zero Vertical Grid) ---
\newenvironment{notationbox}[1][Symbols Used Here]{
    \par\vspace{0.15cm}
    \noindent\textbf{\small\color{primaryblue}#1}\par\vspace{0.1cm}
    \begingroup
    \footnotesize
    \rowcolors{2}{codebg}{white}
    \noindent\tabularx{\textwidth}{>{\raggedright\arraybackslash\bfseries}l >{\raggedright\arraybackslash}X >{\raggedright\arraybackslash}p{3.8cm}}
    \arrayrulecolor{primaryblue}\toprule[1.1pt]
    \rowcolor{primaryblue!10}
    \textcolor{primaryblue}{\textbf{Symbol}} & \textcolor{primaryblue}{\textbf{Plain-English Meaning}} & \textcolor{primaryblue}{\textbf{Example / Type}} \\
    \arrayrulecolor{codeframe}\midrule[0.6pt]
}{
    \arrayrulecolor{primaryblue}\bottomrule[1.1pt]
    \endtabularx
    \endgroup
    \vspace{0.2cm}\par
}

% --- Print-First Pen-and-Paper Exercise Environment (Mode Pill + Printed Page Ref, Compact) ---
% Usage: \begin{tryitbox}{<Mode>}{<Short Title>}{<label-id>}
% Modes: Trace | Debug | Twist | Edge Cases | Triage | Derive
\newcounter{exercise}
\newtcolorbox{tryitbox}[3]{
    enhanced,
    step=exercise,
    colback=codegreen!3, colframe=codegreen!45,
    colbacktitle=codegreen!14, coltitle=codegreen!85!black,
    borderline west={3.5pt}{0pt}{codegreen},
    arc=3pt, boxrule=0.6pt,
    left=10pt, right=10pt, top=7pt, bottom=7pt,
    toptitle=4pt, bottomtitle=4pt,
    before skip=9pt, after skip=9pt,
    fonttitle=\bfseries,
    title={Exercise \theexercise\hspace{0.5em}{\colorbox{codegreen!85!black}{\color{white}\scriptsize\bfseries\;#1\;}}\hspace{0.5em}#2 \hfill {\normalfont\footnotesize\color{codegray}Answer: p.~\pageref*{sol:#3}}}
}

% --- Modern C++23 Code Listing Setup (Vivid Colors + Digit-Separator Safe) ---
\lstset{
    language=C++,
    basicstyle=\small\ttfamily\color{codeink},
    keywordstyle=\color{codekw}\bfseries,
    morekeywords={constexpr,noexcept,nullptr,static_assert,auto,override,final,decltype,concept,requires},
    keywordstyle=[2]\color{codetype}\bfseries,
    morekeywords=[2]{std,vector,span,deque,string,string_view,size_t,int64_t,uint32_t,uint64_t,optional,pair,tuple,array,priority_queue,unordered_map,unordered_set,map,set,ranges,views,nodiscard},
    moredelim=[l][\color{codeblue}\bfseries]{\#},
    deletestring=[b]',
    commentstyle=\color{codegreen}\itshape,
    stringstyle=\color{codestr},
    numberstyle=\tiny\color{codegray},
    numbers=left,
    numbersep=8pt,
    xleftmargin=24pt,
    framexleftmargin=22pt,
    framexrightmargin=4pt,
    framextopmargin=6pt,
    framexbottommargin=6pt,
    backgroundcolor=\color{codebg},
    frame=single,
    rulecolor=\color{codeframe},
    aboveskip=14pt,
    belowskip=12pt,
    abovecaptionskip=6pt,
    belowcaptionskip=8pt,
    breaklines=true,
    breakatwhitespace=true,
    tabsize=4,
    showstringspaces=false,
    captionpos=t
}
\AddToHook{env/lstlisting/before}{\Needspace*{6\baselineskip}}

\begin{document}

% --- Modern Title Banner (No Academic Paper Abstract/Author Block) ---
\thispagestyle{plain}
\begin{tcolorbox}[
    enhanced,
    colback=primaryblue!6, colframe=primaryblue!20,
    borderline west={5pt}{0pt}{primaryblue},
    arc=4pt, boxrule=0.6pt,
    left=14pt, right=14pt, top=12pt, bottom=12pt,
    before skip=0pt, after skip=10pt
]
    {\footnotesize\bfseries\color{accentteal}MODULE XX \quad|\quad ALGORITHMS \& DATA STRUCTURES STUDY GUIDE}\\[5pt]
    {\Huge\bfseries\color{primaryblue}<Document Title>}\\[5pt]
    {\large\color{codegray}<Document Subtitle>}\\[6pt]
    {\footnotesize\color{codegray}Updated \today}
\end{tcolorbox}

\begin{overviewbox}[What You'll Learn]
<3-5 plain-English sentences summarizing topic, scope, and audience>
\end{overviewbox}

\vspace{2pt}
{\setlength{\parskip}{1pt}\small\tableofcontents}

\begin{prereqbox}[Before You Start: Basics \& Stuff to Know]
% Teach every prerequisite math concept, notation convention, and prior-module
% link needed for this chapter. Make this section as thorough and as long as
% the topic genuinely requires (the box breaks cleanly across pages).
\end{prereqbox}

% Every major section starts cleanly on a new page
\renewcommand{\sectionbreak}{\clearpage}

% Document sections follow here...

% --- Practice Sheet: Mixed Pen-and-Paper Drills (include whenever tryitbox is used) ---
% \section*{Practice Sheet: Mixed Pen-and-Paper Drills}
% \addcontentsline{toc}{section}{Practice Sheet: Mixed Pen-and-Paper Drills}
% \markboth{Practice Sheet: Mixed Pen-and-Paper Drills}{}
% (5-6 mixed cold-start tryitbox drills spanning all 6 modes)

% --- Solutions to Pen-and-Paper Exercises (include whenever tryitbox is used) ---
% \section*{Solutions to Pen-and-Paper Exercises}
% \addcontentsline{toc}{section}{Solutions to Pen-and-Paper Exercises}
% \markboth{Solutions to Pen-and-Paper Exercises}{}
% \begin{enumerate}
%     \item \label{sol:ex1}\textbf{Exercise 1 (<Mode>) --- <Exercise Title>:} <Concise verifiable solution.>
%     \trapnote{<1-line diagnostic for the most common mistake.>}
% \end{enumerate}

% --- Version History (always the last section of the document) ---
\section*{Version History}
\addcontentsline{toc}{section}{Version History}
\markboth{Version History}{}

\begin{center}
\begingroup
\small
\rowcolors{2}{codebg}{white}
\begin{tabularx}{\textwidth}{>{\bfseries}l >{\raggedright\arraybackslash}X}
\arrayrulecolor{primaryblue}\toprule[1.2pt]
\rowcolor{primaryblue!10}
\textcolor{primaryblue}{\textbf{Date}} & \textcolor{primaryblue}{\textbf{Change}} \\
\arrayrulecolor{codeframe}\midrule[0.6pt]
<YYYY-MM-DD> & Document created. \\
\arrayrulecolor{primaryblue}\bottomrule[1.2pt]
\end{tabularx}
\endgroup
\end{center}

\end{document}
```

### Modern Table Layout Conventions (Zero Vertical Grid Lines)

Never use 1999-style vertical grid lines (`|...|...|`) or cramped `\hline` borders in tables. Use `booktabs` (`\toprule`, `\midrule`, `\bottomrule`), a soft `\rowcolor{primaryblue!10}` header row, gentle `\rowcolors{2}{codebg}{white}` zebra striping, and explicit wrapping column widths (`>{\raggedright\arraybackslash}p{...}` / `X`) so wide columns never crush narrow ones.

- **Pattern Recognition Table**:
  ```latex
  \begingroup\small\rowcolors{2}{codebg}{white}
  \begin{tabularx}{\textwidth}{>{\raggedright\arraybackslash}p{4.3cm} >{\raggedright\arraybackslash}X >{\raggedright\arraybackslash\bfseries}p{4.0cm}}
  \arrayrulecolor{primaryblue}\toprule[1.2pt]
  \rowcolor{primaryblue!10}
  \textcolor{primaryblue}{\textbf{Keywords in the Problem}} & \textcolor{primaryblue}{\textbf{Plain English Meaning}} & \textcolor{primaryblue}{\textbf{Tool to Use}} \\
  \arrayrulecolor{codeframe}\midrule[0.6pt]
  ... & ... & ... \\
  \arrayrulecolor{primaryblue}\bottomrule[1.2pt]
  \end{tabularx}\endgroup
  ```
- **Complexity and Summary Table** (use `xltabular` when > 15 rows):
  ```latex
  \begingroup\small\rowcolors{2}{codebg}{white}
  \begin{tabularx}{\textwidth}{>{\raggedright\arraybackslash\bfseries}p{4.3cm} >{\centering\arraybackslash}p{1.5cm} >{\centering\arraybackslash}p{1.5cm} >{\raggedright\arraybackslash}X}
  \arrayrulecolor{primaryblue}\toprule[1.2pt]
  \rowcolor{primaryblue!10}
  \textcolor{primaryblue}{\textbf{Task / Operation}} & \textcolor{primaryblue}{\textbf{Time}} & \textcolor{primaryblue}{\textbf{Space}} & \textcolor{primaryblue}{\textbf{Use When}} \\
  \arrayrulecolor{codeframe}\midrule[0.6pt]
  ... & ... & ... & ... \\
  \arrayrulecolor{primaryblue}\bottomrule[1.2pt]
  \end{tabularx}\endgroup
  ```

---

## Platform-Agnostic Rule (Strict)

**Never name or link to any specific competitive programming or interview
platform** (LeetCode, HackerRank, Codeforces, AtCoder, etc.).

- Do NOT write "LeetCode #22", "as seen on HackerRank", or link to platform
  forums/discuss sections.
- DO refer to problems by their mathematical or algorithmic name:
  "Generate Parentheses", "All Permutations of a Sequence", "N-Queens Problem",
  "Static Range Sum Queries", "Finding the Missing Number".
- Practice references should point to curated open educational resources
  (`cp-algorithms.com`, Project Euler with specific problem numbers, AoPS wiki,
  Brilliant.org).

---

## Visual Representations (Diagrams)

Where visual representation significantly accelerates comprehension, include a
diagram. Diagrams are strongly recommended for:

- Recursion trees, call stacks, and unwinding phases
- Backtracking decision trees (crucial: explicitly mark pruned/abandoned branches)
- Graph traversal orders (BFS layers vs DFS search paths)
- Array transformations, prefix sum constructions, and two-pointer intervals
- State transitions in dynamic programming

### Permitted Diagram Approaches (TeX Live standard)

1. **TikZ** (`\usepackage{tikz}`) — The primary tool for flowcharts, graphs, arrays with
   pointers, memory layouts, grids, and annotated conceptual diagrams. Do NOT be afraid
   to use `TikZ`.
2. **`forest` package** (`\usepackage{forest}`) — The primary tool for clean,
   structured tree diagrams (backtracking branches, recursion trees, binary search intervals).
3. **Verbatim ASCII/Unicode text** — Only use this as a last resort or for simple, raw
   console output traces where a graphical layout provides no extra value.

### Diagram Rules & Visual Styling
- **Page-Wide Layout (No Double-Scaling)**: Diagrams must be designed naturally within the A4 `1in`-margin `\textwidth` ($\approx 15.9\text{ cm}$), using explicit `text width` on multi-line nodes so text wraps cleanly inside borders. **Never stack `\resizebox{\textwidth}{!}` on top of `scale=`** — fix overflowing coordinates or node widths at the source so fonts stay consistent and readable.
- **Unified, Restrained Color Palette (Code-Block-Harmonized)**: Prefer the canonical `\tikzset` styles (`lmbox`, `lmactive`, `lmaccepted`, `lmpruned`, `lmarrow`, `lmmuted`, `lmprunedarrow`) defined in the preamble:
  - Base backgrounds: `codebg` (`RGB{248, 249, 250}`) or crisp white.
  - Borders and structural outlines: `codeframe` (`RGB{210, 215, 222}`) or `primaryblue` (`RGB{24, 75, 140}`).
  - Primary highlights, active elements, headers: `primaryblue` (`RGB{24, 75, 140}`) or `codeblue` (`RGB{20, 90, 180}`).
  - Success, accepted states, matched elements: `codegreen` (`RGB{40, 130, 60}`).
  - Annotations, indices, secondary text: `codegray` (`RGB{120, 120, 120}`).
  - Pruned, aborted, conflict, or rolled-back paths: Muted dark red (`red!70!black`) or `codegray` with dashed lines. **Reserve muted red strictly for pruned/error/conflict states** — never use ad-hoc red shades (`red!15`, `red!80!black`) for neutral partitions, valid nodes, or symmetry axes.
  - Strictly avoid: Random saturated colors, neon fills, bright yellow, or uncoordinated multi-color rainbows. Visual styling must feel calm, cohesive, and professional across the entire monograph.
- **Avoid Display Math (`$$...$$`) Inside TikZ Nodes**: Use inline math (`$...$`) or compact `array`/`aligned` environments inside nodes with explicit `text width` to prevent vertical overflow across panel dividers.
- **Iterative Compilation Expected**: LaTeX graphical packages can be syntactically fragile (e.g., missing a semicolon or brace). **Do not avoid `TikZ` or `forest` out of fear of compilation errors.** If your code fails to build, read the `pdflatex` error log and fix it iteratively until it compiles. The document will not be manually maintained by a human, so agent-led iterative fixing is expected.
- Every diagram must have a caption or explanatory text directly adjacent to it (and a `\label{fig:...}` so automated tooling can locate diagram pages for Pass 4 visual inspection).
- In backtracking trees, always visualize **pruning**: show where invalid paths are aborted (e.g., marked with `$\times$` or dashed `lmprunedarrow` branches) so the reader sees how the search space is trimmed.
- Compile immediately after adding TikZ/forest diagrams to verify syntax.

---

## The Master Decision Index (`00.problem_solving_guide.tex`)

The entire library is indexed and navigated through a central **Master
Problem-Solving & Decision Guide** (`learning_materials/00.problem_solving_guide.tex`):

- **Purpose**: The single document you open when facing an unfamiliar problem
  to immediately diagnose which algorithmic technique and topic module applies.
- **Contents**:
  1. **4-Step Cold-Start Triage Funnel**: Input-Shape Router (`fig:input_router`),
     follow-up Yes/No Goal Decision Ladders (`fig:goal_opt_feas`,
     `fig:goal_count_query`) covering all 17 modules with clickable `\modlink`
     jumps, Input-Size Constraint Sieve, False-Friends disambiguation table,
     and Worked Cold-Start Walkthroughs.
  2. **Symptom-First Problem Signal Index**: Consolidated master lookup tables
     grouped by problem domain/symptom cluster so readers never have to guess a
     module number first:
     `| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |`
  3. **Module Registry**: Index of all available topic modules with a concise
     summary of their contents and clickable `\modlink` targets.
- **Maintenance**: When a new topic module is created, its pattern recognition
  rows and summary are integrated into the Master Decision Guide, and both
  documents are compiled. The Master Guide is a permanent, living tool that
  gains value with every addition.

---

## LaTeX Build, Automated Verification & Visual Inspection Process

- **Automated Verification Helper (`learning_materials/verify_learning_materials.py`)**:
  Run the verification script to perform zero-token hygiene checks (Clean Directory Policy, UTF-8 BOMs, raw Markdown, non-ASCII characters, platform-agnostic rule, `using namespace std`), standalone C++23 compile checks, `pdflatex` double-compilation, automatic auxiliary cleanup, and selective diagram-page rendering:
  ```bash
  python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --cpp --pdf --render-diagrams <scratch_dir>
  ```
  To rebuild the unified single-PDF compendium (`complete_study_guide.pdf`) combining all modules with one TOC and collapsible sidebar bookmarks:
  ```bash
  python3 learning_materials/verify_learning_materials.py --book
  ```
- **Manual `pdflatex` fallback** (always compile **twice** with `-interaction=nonstopmode` inside `learning_materials/`):
  ```bash
  pdflatex -interaction=nonstopmode XX.<file>.tex
  pdflatex -interaction=nonstopmode XX.<file>.tex
  ```
- **Selective Visual Image Inspection Flow (`pdftoppm`)**:
  To avoid wasting vision tokens on plain-text pages, prefer rendering **only pages containing diagrams, `notationbox`/`tryitbox` blocks, or complex tables** (using `--render-diagrams <scratch_dir>` or `pdftoppm -png -r 150 -f <page> -l <page> XX.<file>.pdf <scratch_dir>/page`). Inspect those PNGs to audit layout quality, label readability, margin compliance, and color harmony.
- **Mandatory cleanup**: Immediately after building and inspecting (whether successful or failed), delete all rendered temporary PNG images, any scratch directories, and all auxiliary build files (`.aux`, `.log`, `.out`, `.toc`, `.synctex.gz`, etc.). Only `XX.<file>.tex` and `XX.<file>.pdf` may remain.
- When generating large files (over ~300 lines), use scripts located outside
  `learning_materials/` (such as the agent's external scratch directory) or
  stream content via file-writing tools. Never create or leave generator scripts
  or scratch folders inside `learning_materials/`.

---

## Agent Workflow

When creating or revising a learning material:

1. Read this skill file (`SKILL.md`). If executing the library overhaul, also check `.agents/plans/learning_materials_overhaul.md` for open checkpoints.
2. Use the **Canonical LaTeX Styling and Preamble** defined directly above in
   this skill (do not look up or depend on other `.tex` files).
3. Check `learning_materials/00.problem_solving_guide.tex` for existing coverage
   and planned scope. Assign the next sequential two-digit prefix `XX.`.
4. Author or revise the `XX.<topic>.tex` file adhering to all 10 mandatory sections,
   the Pedagogical Writing Style (4-beat Origin Stories, local `notationbox` tables,
   2–4 `tryitbox` pen-and-paper drills + Solutions appendix, 5-line paragraph cap),
   platform-agnostic rules, and diagram guidelines.
5. Add or append the **Version History** entry at the end of the document.
6. Run `python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --cpp --pdf --render-diagrams <scratch_dir>` (or run `pdflatex` twice + `g++ -std=c++23` + `pdftoppm` manually), verifying zero hygiene errors, zero C++ warnings/errors, and clean exit code 0.
7. **Mandatory Multi-Pass Review & Visual Inspection**:
   - Inspect rendered diagram/box PNG pages to evaluate spatial collisions, arrow routing, label clarity, page-wide proportions, and color harmony.
   - Execute mathematical accuracy and C++ code audits.
   - Iteratively patch any defects in `.tex`, recompile, re-render, and re-inspect until visually and pedagogically excellent.
8. Remove all auxiliary build files and temporary rendered images. Verify that the
   `learning_materials/` directory contains no scratch directories, build artifacts,
   or temporary scripts.
9. Update the Master Decision Guide (`00.problem_solving_guide.tex`) with the new
   topic's pattern recognition rows and update its module status. Add a Version
   History entry to the Master Decision Guide describing that change.
10. Recompile the Master Decision Guide cleanly and clean up build artifacts.
11. Report page counts and compile status to the user.

---

## Mandatory Quality and Accuracy Review Pass

After creating or significantly revising a learning material document, make a multi-pass review for content, code examples, and visual representations (diagrams) in order to detect and eliminate errors.

- **Pass 1 (Content and Mathematical Accuracy)**: Verify all definitions, mathematical formulas, theorems, step-by-step calculations in worked examples, pen-and-paper exercise solutions, complexity claims, and table values. Check that all numbers actually match calculations without skipped or erroneous steps.
- **Pass 2 (C++ Code Examples & Automated Hygiene)**:
  - Run `python3 learning_materials/verify_learning_materials.py learning_materials/XX.<file>.tex --cpp` to verify zero UTF-8 BOMs, zero raw Markdown (`**`/`\``), zero raw non-ASCII punctuation, zero platform names, and clean compilation of every standalone listing under `g++ -std=c++23 -fsyntax-only -Wall -Wextra`.
  - Manually review every code listing for algorithmic logic, off-by-one errors, bounds safety (e.g., `n == 0`, `k == 0`, negative values), integer overflow, safe sentinel values (`INF = max() / 2`), container usage (`std::vector`, `std::span`, `std::ranges`), `[[nodiscard]]`, and C++23 idiomatic correctness.
- **Pass 3 (Visual Representations and Diagrams Logic)**: Double-check all visual representations (TikZ/`forest` figures, recursion trees, decision trees, state tables, grid layouts, call stacks). Ensure that every node label, cell value, coordinate, and transition matches the accompanying mathematical text and code indexing. For backtracking trees, ensure pruned branches are explicitly marked (`$\times$` or `PRUNED`). Verify that all tables and diagrams have adjacent explanatory captions and `\label{fig:...}` tags.
- **Pass 4 (Visual & Pedagogical Image Inspection Pass via `pdftoppm`)**:
  - Render PDF pages containing diagrams or newly added visual boxes to PNG (`--render-diagrams <scratch_dir>` or `pdftoppm -png -r 150 -f <p> -l <p> <pdf> <scratch_prefix>`).
  - Read and inspect rendered images using image-inspection tools to verify aesthetics and pedagogy directly:
    1. **Spatial collisions & overlapping labels**: Ensure labels never collide, text stays strictly within node borders, and mathematical subscripts are crisp.
    2. **Arrow routing and edge readability**: Ensure arrows do not awkwardly cross each other or pass directly through labels without clear clearance.
    3. **Page-wide proportions**: Ensure diagrams span `\textwidth` naturally without double-scaling or clipping into page margins.
    4. **Restrained color harmony**: Ensure all diagrams use the code-block-harmonized color palette (`primaryblue`, `codebg`, `codeframe`, `codegreen`, `codeblue`, `codegray`, and `red!70!black` strictly for pruned/error/conflict states).
    5. **Pedagogical impact**: Ensure the diagram conveys the core algorithmic intuition instantly to a visual learner at 100% view scale.
  - Fix any layout or visual bugs in the `.tex` source, recompile, re-render, and re-verify until pristine. Clean up all PNGs before finishing.
- **Pass 5 (Ultra-Picky Mentoring & Comprehension Pass)**:
  - Re-read the entire monograph from line 1 to the end strictly in character as a **capable programmer who does not remember ~90% of formal math**—never letting an unexplained alien term or skipped step slide.
  - Flag and improve every occurrence of:
    1. **Unexplained terminology**: Real math words (*bijection*, *Stirling numbers*, *Catalan numbers*, *coprime*, *monoid*, *singleton*, *collinear*, `iff`, etc.) used before being clearly defined in plain English.
    2. **Formula-before-intuition**: Named sequences, theorems, or recurrences dropped before a small concrete hand-listed case ($n = 2, 3$) shows what is actually happening.
    3. **Skipped algebra steps**: Non-obvious `=` transitions lacking the 2–3 middle steps or a quick numeric check.
    4. **Drive-by subsections**: Compressed 2-sentence definition + recurrence dumps missing a concrete example or programming motivation.
    5. **Incomplete onboarding**: Check that **Before You Start: Basics & Stuff to Know** (`prereqbox`) genuinely teaches every prerequisite symbol, math refresher, and prior concept the chapter draws on (taking as much space as needed).
  - Verify that the tone stays respectful, clear, and mentor-like (teaching real vocabulary cleanly rather than dumbing it down or skipping explanations).

---

When editing an existing learning material, always append a new row to its
Version History section (today's date plus a one-line description of what
changed) before recompiling. If the document has no Version History section
yet, add one containing the entry for this change.
