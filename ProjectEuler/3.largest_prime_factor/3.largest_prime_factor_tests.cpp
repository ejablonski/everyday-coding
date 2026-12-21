#include "3.largest_prime_factor.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE3;

TEST_CASE("ProjectEuler 3 - Largest Prime Factor", "[ProjectEuler][3][primes][prime-factorization][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: prime factors of 13195 are 5, 7, 13 and 29 (largest is 29)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=3
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
