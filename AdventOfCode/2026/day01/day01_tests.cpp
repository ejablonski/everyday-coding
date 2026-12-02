#include "aoc_utils.hpp"
#include "day01.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2026::Day01;

TEST_CASE("AdventOfCode 2026 Day 1 - Examples", "[AdventOfCode][2026][day01]")
{
    const auto example = aoc::dedent(R"(
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 186276); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 193050); }
}

TEST_CASE("AdventOfCode 2026 Day 1", "[AdventOfCode][2026][day01][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2026/day01/input.txt");
    }

    SECTION("Part 1")
    {
        const auto answer = Solution::part1(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }

    SECTION("Part 2")
    {
        const auto answer = Solution::part2(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }
}
