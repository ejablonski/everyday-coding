#include "211.divisor_square_sum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE211;

TEST_CASE("ProjectEuler 211 - Divisor Square Sum", "[ProjectEuler][211][number-theory][divisors][sieve]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: sigma_2(10) = 130

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=211
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
