#include "20.factorial_digit_sum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE20;

TEST_CASE("ProjectEuler 20 - Factorial Digit Sum", "[ProjectEuler][20][big-integer][math][factorial]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 10! = 3628800, digit sum = 27

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=20
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
