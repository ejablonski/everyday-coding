#include "aoc_utils.hpp"
#include "day05.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2024::Day05;

TEST_CASE("AdventOfCode 2024 Day 5 - Examples", "[AdventOfCode][2024][day05]")
{
    const auto example = aoc::dedent(R"(
        47|53
        97|13
        97|61
        97|47
        75|29
        61|13
        75|53
        29|13
        97|29
        53|29
        61|53
        97|53
        61|29
        47|13
        75|47
        97|75
        47|61
        75|61
        47|29
        75|13
        53|13

        75,47,61,53,29
        97,61,53,29,13
        75,29,13
        75,97,47,61,53
        61,13,29
        97,13,75,29,47
    )");

    SECTION("Example - Part 1") { REQUIRE(Solution::part1(example) == 143); }
    SECTION("Example - Part 2") { REQUIRE(Solution::part2(example) == 123); }
}

TEST_CASE("AdventOfCode 2024 Day 5", "[AdventOfCode][2024][day05][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2024/day05/input.txt");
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
