#include "aoc_utils.hpp"
#include "day07.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day07;

TEST_CASE("AdventOfCode 2024 Day 7 - Examples", "[AdventOfCode][2024][day07]")
{
    const auto example = aoc::dedent(R"(
        190: 10 19
        3267: 81 40 27
        83: 17 5
        156: 15 6
        7290: 6 8 6 15
        161011: 16 10 13
        192: 17 8 14
        21037: 9 7 18 13
        292: 11 6 16 20
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 3749); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 11387); }
}

TEST_CASE("AdventOfCode 2024 Day 7", "[AdventOfCode][2024][day07][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day07/input.txt");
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
