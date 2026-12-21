#include "55.lychrel_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE55;

TEST_CASE("ProjectEuler 55 - Lychrel Numbers", "[ProjectEuler][55][big-integer][palindrome][simulation]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 47 takes 1 step; 349 takes 3 steps; 196 is a Lychrel candidate

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=55
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
