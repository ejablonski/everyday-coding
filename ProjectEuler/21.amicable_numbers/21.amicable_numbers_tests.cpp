#include "21.amicable_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE21;

TEST_CASE("ProjectEuler 21 - Amicable Numbers", "[ProjectEuler][21][math][number-theory][divisors]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: d(220) = 284 and d(284) = 220

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=21
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
