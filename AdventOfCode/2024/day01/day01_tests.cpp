#include "aoc_utils.hpp"
#include "day01.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day01;

TEST_CASE("AdventOfCode 2024 Day 1 - Examples", "[AdventOfCode][2024][day01]")
{
    const auto example = aoc::dedent(R"(
        3   4
        4   3
        2   5
        1   3
        3   9
        3   3
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 11); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 31); }
}

TEST_CASE("AdventOfCode 2024 Day 1", "[AdventOfCode][2024][day01][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day01/input.txt");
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
