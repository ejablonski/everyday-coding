#include "16.power_digit_sum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE16;

TEST_CASE("ProjectEuler 16 - Power Digit Sum", "[ProjectEuler][16][big-integer][math][digits]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 2^15 = 32768, digit sum = 26

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=16
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
