#include "aoc_utils.hpp"
#include "day02.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2026::Day02;

TEST_CASE("AdventOfCode 2026 Day 2 - Examples", "[AdventOfCode][2026][day02]")
{

    SECTION("Example - Part 1")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"(obbvb)");
        const auto input_2 = aoc::dedent(R"(roygbv)");
        const auto input_3 = aoc::dedent(R"(vbgyor)");
        const auto input_4 = aoc::dedent(R"(vvvvvv)");

        REQUIRE(s.part1(input_1) == 16);
        REQUIRE(s.part1(input_2) == 11);
        REQUIRE(s.part1(input_3) == 30);
        REQUIRE(s.part1(input_4) == 35);
    }

    SECTION("Example - Part 2")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"(rybryb)");
        const auto input_2 = aoc::dedent(R"(vrvbvg)");

        REQUIRE(s.part2(input_1) == 32);
        REQUIRE(s.part2(input_2) == 33);
    }
}

TEST_CASE("AdventOfCode 2026 Day 2", "[AdventOfCode][2026][day02][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2026/day02/input.txt");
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
