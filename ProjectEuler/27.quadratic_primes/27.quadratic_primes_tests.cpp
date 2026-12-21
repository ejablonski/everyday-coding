#include "27.quadratic_primes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE27;

TEST_CASE("ProjectEuler 27 - Quadratic Primes", "[ProjectEuler][27][primes][number-theory][brute-force]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: n^2 + n + 41 produces 40 primes for 0 <= n <= 39

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=27
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
