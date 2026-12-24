#include "5.smallest_multiple.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE5;

TEST_CASE("ProjectEuler 5 - Smallest Multiple", "[ProjectEuler][5][lcm][gcd][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: smallest number divisible by 1..10 is 2520

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=5
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 232792560);
    }
}
