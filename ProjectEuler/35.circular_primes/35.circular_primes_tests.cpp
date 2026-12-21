#include "35.circular_primes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE35;

TEST_CASE("ProjectEuler 35 - Circular Primes", "[ProjectEuler][35][primes][digits][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 13 circular primes below 100

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=35
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
