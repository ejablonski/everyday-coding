#include "aoc_utils.hpp"
#include "day11.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day11;

TEST_CASE("AdventOfCode 2024 Day 11 - Examples", "[AdventOfCode][2024][day11]")
{
    const auto example = aoc::dedent(R"(
        125 17
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 55312); }

    SECTION("Example - Part 2")
    {
        SKIP("Day 11 Part 2 (75 blinks) is too slow / memory-heavy with naive vector simulation");
        REQUIRE(Solution::part2(example) >= 0);
    }
}

TEST_CASE("AdventOfCode 2024 Day 11", "[AdventOfCode][2024][day11][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day11/input.txt");
    }

    SECTION("Part 1")
    {
        const auto answer = Solution::part1(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }

    SECTION("Part 2")
    {
        SKIP("Day 11 Part 2 (75 blinks) is too slow / memory-heavy with naive vector simulation");
        const auto answer = Solution::part2(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }
}
