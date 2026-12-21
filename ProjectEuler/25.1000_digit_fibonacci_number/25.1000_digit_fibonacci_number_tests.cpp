#include "25.1000_digit_fibonacci_number.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE25;

TEST_CASE("ProjectEuler 25 - $1000$-digit Fibonacci Number", "[ProjectEuler][25][fibonacci][big-integer][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: F_12 = 144 is the first term to contain 3 digits

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=25
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
