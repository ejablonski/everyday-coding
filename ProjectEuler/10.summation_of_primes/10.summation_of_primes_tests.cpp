#include "10.summation_of_primes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE10;

TEST_CASE("ProjectEuler 10 - Summation of Primes", "[ProjectEuler][10][primes][sieve][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: sum of primes below 10 is 2 + 3 + 5 + 7 = 17

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=10
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
