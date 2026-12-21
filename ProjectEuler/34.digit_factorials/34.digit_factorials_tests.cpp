#include "34.digit_factorials.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE34;

TEST_CASE("ProjectEuler 34 - Digit Factorials", "[ProjectEuler][34][digits][factorial][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 145 = 1! + 4! + 5!

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=34
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
