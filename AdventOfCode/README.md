# Advent of Code Scaffold

C++23 + Catch2 v3 + `scnlib` setup for Advent of Code solutions.

## How Input Reading Works (`aoc::read_input()`)

Puzzle inputs are loaded via `aoc::read_input()` in `common/aoc_utils.hpp`:

```cpp
inline std::optional<std::string>
read_input(std::string_view filename = "input.txt",
           std::source_location loc = std::source_location::current())
{
    const auto dir = std::filesystem::path(loc.file_name()).parent_path();
    return read_file(dir / filename);
}
```

- **Call-site resolution:** `std::source_location::current()` is a default argument, so the compiler evaluates it at the **call site** (e.g., `2026/day01/day01_tests.cpp`), not inside `aoc_utils.hpp`.
- **Working-directory independent:** CMake passes the source file path to the compiler, `.parent_path()` resolves the day's folder, and `dir / filename` opens `input.txt` right next to `dayXX_tests.cpp` — regardless of where you run `ctest` or the test binary from.
- **Line-ending normalization:** All `\r` characters are stripped so `\r\n` and `\n` behave identically.
- **Safe skipping:** If `input.txt` does not exist, `read_input()` returns `std::nullopt` and the test calls `SKIP(...)` (exit code `4`, marked as skipped in CTest rather than failing).
- **Private by default:** `AdventOfCode/**/input*.txt` is ignored in `.gitignore` so personal puzzle inputs are never committed.

> **Gotcha:** Always call `aoc::read_input()` directly from `dayXX_tests.cpp` (or forward `std::source_location`). Calling it from a shared helper header resolves relative to that header's directory instead.

## Where to Put Your Input

Save your personal input next to the day's test file:

```text
AdventOfCode/
└── 2026/
    └── day01/
        ├── day01.hpp
        ├── day01_tests.cpp
        └── input.txt          <-- put your puzzle input here (gitignored)
```

You can also pass a custom filename if you keep multiple files in the same folder:

```cpp
const auto sample = aoc::read_input("input_sample.txt");
```

## Running Tests & Seeing Your Answers

By default, Catch2 only prints `CAPTURE(answer)` when an assertion **fails**. While `REQUIRE(answer >= 0)` passes, Catch2 hides the captured value.

- **Show captured answers without changing code** (pass `-s` / `--success`):
  ```bash
  ./build/AdventOfCode/AdventOfCodeSolutions "[day01]" -s
  ```
- **Run via CTest:**
  ```bash
  ctest --test-dir build -R "AdventOfCode 2026 Day 1" --output-on-failure
  ```
- **Workflow tip:** While solving, either run with `-s` or temporarily print with `WARN("Part 1: " << answer);` / `std::println(...)`. Once Advent of Code accepts your answer, lock it in as a regression test:
  ```cpp
  REQUIRE(answer == 123456);
  ```

## Included Utilities (`common/aoc_utils.hpp` & `scnlib`)

| Helper | Purpose |
|---|---|
| `aoc::read_input(filename)` | Reads `input.txt` (or custom file) next to the calling `.cpp` file. |
| `aoc::lines(sv, skip_empty)` | Zero-copy split into `std::vector<std::string_view>` lines. |
| `aoc::blocks(sv)` | Splits input on blank lines (`\n\n`). |
| `aoc::dedent(sv)` | Strips blank edge lines and common indentation for inline `R"(...)"` examples. |
| `aoc::trim(sv)` | Strips leading/trailing ASCII whitespace. |
| `aoc::extract_ints<T>(sv)` | Extracts all integers of type `T` (default `long long`) ignoring surrounding text. |
| `aoc::Grid::from_input(sv)` | 2D character grid view with `rows()`, `cols()`, `in_bounds()`, `at()`, `find()`, `find_all()`. |
| `aoc::Point`, `kDir4`, `kDir8` | 2D `{r, c}` coordinate with `+`/`-` and 4-/8-neighbor direction tables. |
| `scn::scan<...>(line, fmt)` | Structured parsing from `scnlib` (e.g., `scn::scan<int, int>(line, "{} {}")`). |

## Adding a New Day

1. Create `AdventOfCode/<year>/day<XX>/day<XX>.hpp` and `day<XX>_tests.cpp`.
2. Add `<year>/day<XX>/day<XX>_tests.cpp` to `add_executable(AdventOfCodeSolutions ...)` in `AdventOfCode/CMakeLists.txt`.
3. Drop your puzzle input into `AdventOfCode/<year>/day<XX>/input.txt` and build.
