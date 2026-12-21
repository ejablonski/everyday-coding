#include "33.digit_cancelling_fractions.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE33;

TEST_CASE("ProjectEuler 33 - Digit Cancelling Fractions", "[ProjectEuler][33][fractions][math][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 49/98 = 4/8 is a non-trivial digit cancelling fraction

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=33
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
