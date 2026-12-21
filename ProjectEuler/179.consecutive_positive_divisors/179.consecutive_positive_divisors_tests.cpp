#include "179.consecutive_positive_divisors.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE179;

TEST_CASE("ProjectEuler 179 - Consecutive Positive Divisors", "[ProjectEuler][179][number-theory][divisors][sieve]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 14 and 15 both have 4 divisors

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=179
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
