#include "aoc_utils.hpp"
#include "day09.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day09;

TEST_CASE("AdventOfCode 2024 Day 9 - Examples", "[AdventOfCode][2024][day09]")
{
    const auto example = aoc::dedent(R"(
        2333133121414131402
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 1928); }

    SECTION("Example - Part 2")
    {
        SKIP("Day 9 Part 2 solution not yet implemented");
        REQUIRE(Solution::part2(example) == 2858);
    }
}

TEST_CASE("AdventOfCode 2024 Day 9", "[AdventOfCode][2024][day09][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day09/input.txt");
    }

    SECTION("Part 1")
    {
        const auto answer = Solution::part1(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }

    SECTION("Part 2")
    {
        SKIP("Day 9 Part 2 solution not yet implemented");
        const auto answer = Solution::part2(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }
}
