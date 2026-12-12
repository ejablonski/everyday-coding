#include "aoc_utils.hpp"
#include "day02.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day02;

TEST_CASE("AdventOfCode 2024 Day 2 - Examples", "[AdventOfCode][2024][day02]")
{
    const auto example = aoc::dedent(R"(
        7 6 4 2 1
        1 2 7 8 9
        9 7 6 2 1
        1 3 2 4 5
        8 6 4 4 1
        1 3 6 7 9
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 2); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 4); }
}

TEST_CASE("AdventOfCode 2024 Day 2", "[AdventOfCode][2024][day02][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day02/input.txt");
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
