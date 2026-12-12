#include "aoc_utils.hpp"
#include "day08.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day08;

TEST_CASE("AdventOfCode 2024 Day 8 - Examples", "[AdventOfCode][2024][day08]")
{
    const auto example = aoc::dedent(R"(
        ............
        ........0...
        .....0......
        .......0....
        ....0.......
        ......A.....
        ............
        ............
        ........A...
        .........A..
        ............
        ............
    )");

    SECTION("Example - Part 1")
    {
        SKIP("Day 8 Part 1 solution not yet implemented");
        REQUIRE(Solution::part1(example) == 14);
    }

    SECTION("Example - Part 2")
    {
        SKIP("Day 8 Part 2 solution not yet implemented");
        REQUIRE(Solution::part2(example) == 34);
    }
}

TEST_CASE("AdventOfCode 2024 Day 8", "[AdventOfCode][2024][day08][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day08/input.txt");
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
