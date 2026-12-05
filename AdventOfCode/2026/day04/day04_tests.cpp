#include "aoc_utils.hpp"
#include "day04.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2026::Day04;

TEST_CASE("AdventOfCode 2026 Day 3 - Examples", "[AdventOfCode][2026][day04]")
{

    SECTION("Example - Part 1")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"(
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
        )");

        REQUIRE(s.part1(input_1) == 16);
    }

    SECTION("Example - Part 2")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"()");

        REQUIRE(s.part2(input_1) == 0);
    }
}

TEST_CASE("AdventOfCode 2026 Day 3", "[AdventOfCode][2026][day04][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2026/day04/input.txt");
    }

    SECTION("Part 1")
    {
        Solution s;
        const auto answer = s.part1(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }

    SECTION("Part 2")
    {
        Solution s;
        const auto answer = s.part2(*input);
        CAPTURE(answer);
        REQUIRE(answer >= 0);
    }
}
