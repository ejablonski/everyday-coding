#include "7.10_001st_prime.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE7;

TEST_CASE("ProjectEuler 7 - 10 001st Prime", "[ProjectEuler][7][primes][sieve][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: the 6th prime is 13

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=7
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
