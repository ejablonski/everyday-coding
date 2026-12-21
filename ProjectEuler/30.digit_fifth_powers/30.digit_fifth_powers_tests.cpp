#include "30.digit_fifth_powers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE30;

TEST_CASE("ProjectEuler 30 - Digit Fifth Powers", "[ProjectEuler][30][digits][brute-force][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: sum of 4th-power digit numbers is 19316

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=30
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
