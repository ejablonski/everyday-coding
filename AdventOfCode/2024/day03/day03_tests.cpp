#include "aoc_utils.hpp"
#include "day03.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day03;

TEST_CASE("AdventOfCode 2024 Day 3 - Examples", "[AdventOfCode][2024][day03]")
{
    SECTION("Example - Part 1")
    {
        const auto example = aoc::dedent(R"(
            xmul(2,4)%&mul[3,7]!@^do_not_mul(5,5)+mul(32,64]then(mul(11,8)mul(8,5))
        )");
        REQUIRE(Solution::part1(example) == 161);
    }

    SECTION("Example - Part 2")
    {
        const auto example = aoc::dedent(R"(
            xmul(2,4)&mul[3,7]!^don't()_mul(5,5)+mul(32,64](mul(11,8)undo()?mul(8,5))
        )");
        REQUIRE(Solution::part2(example) == 48);
    }
}

TEST_CASE("AdventOfCode 2024 Day 3", "[AdventOfCode][2024][day03][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day03/input.txt");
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
