#include "aoc_utils.hpp"
#include "day06.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day06;

TEST_CASE("AdventOfCode 2024 Day 6 - Examples", "[AdventOfCode][2024][day06]")
{
    const auto example = aoc::dedent(R"(
        ....#.....
        .........#
        ..........
        ..#.......
        .......#..
        ..........
        .#..^.....
        ........#.
        #.........
        ......#...
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 41); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 6); }
}

TEST_CASE("AdventOfCode 2024 Day 6", "[AdventOfCode][2024][day06][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day06/input.txt");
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
