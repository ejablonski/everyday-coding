#include "47.distinct_primes_factors.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE47;

TEST_CASE("ProjectEuler 47 - Distinct Primes Factors", "[ProjectEuler][47][primes][prime-factorization][sieve]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: first two consecutive with 2 distinct prime factors are 14, 15; first three with 3 are 644, 645, 646

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=47
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
