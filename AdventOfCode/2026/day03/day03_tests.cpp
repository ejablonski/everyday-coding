#include "aoc_utils.hpp"
#include "day03.hpp"
#include <catch2/catch_test_macros.hpp>

using namespace AoC2026::Day03;

TEST_CASE("AdventOfCode 2026 Day 3 - Examples", "[AdventOfCode][2026][day03]")
{

    SECTION("Example - Part 1")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"(
    #...#
    .....
    .....
    .....
    #...#
            )");
        const auto input_2 = aoc::dedent(R"(
    #.###
    .##.#
    ##.##
    .#.#.
    .##.#
            )");
        const auto input_4 = aoc::dedent(R"(
    #...#..
    .......
    ..#...#
    .......
    #...#..
    .......
    ..#...#
            )");
        const auto input_5 = aoc::dedent(R"(
    #.#.#
    .....
    #.#.#
    .....
    #.#.#
            )");
        const auto input_6 = aoc::dedent(R"(
    #####
    #####
    #####
    #####
    #####
            )");

        REQUIRE(s.part1(input_1) == 1);
        REQUIRE(s.part1(input_2) == 1);
        REQUIRE(s.part1(input_4) == 2);
        REQUIRE(s.part1(input_5) == 5);
        REQUIRE(s.part1(input_6) == 30);
    }

    SECTION("Example - Part 2")
    {
        Solution s;

        const auto input_1 = aoc::dedent(R"(
.#...
....#
.....
#....
...#.
        )");
        const auto input_2 = aoc::dedent(R"(
..#..
.....
#...#
.....
..#..
        )");
        const auto input_3 = aoc::dedent(R"(
....#..
.......
#......
.......
......#
.......
..#....
        )");
        const auto input_7 = aoc::dedent(R"(
#..#..#
.......
.......
#..#..#
.......
.......
#..#..#
        )");
        const auto input_5 = aoc::dedent(R"(
#.###
.##.#
##.##
.#.#.
.##.#
        )");
        const auto input_6 = aoc::dedent(R"(
#######
#######
#######
#######
#######
#######
#######
        )");

        REQUIRE(s.part2(input_1) == 1);
        REQUIRE(s.part2(input_2) == 1);
        REQUIRE(s.part2(input_3) == 1);
        REQUIRE(s.part2(input_7) == 6);
        REQUIRE(s.part2(input_5) == 5);
        REQUIRE(s.part2(input_6) == 196);
    }
}

TEST_CASE("AdventOfCode 2026 Day 3", "[AdventOfCode][2026][day03][input]")
{
    const auto input = aoc::read_input();
    if (!input.has_value()) {
        SKIP("Place your personal puzzle input in AdventOfCode/2026/day03/input.txt");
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
