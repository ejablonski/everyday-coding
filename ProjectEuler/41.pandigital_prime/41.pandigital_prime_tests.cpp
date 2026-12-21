#include "41.pandigital_prime.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE41;

TEST_CASE("ProjectEuler 41 - Pandigital Prime", "[ProjectEuler][41][primes][pandigital][permutations]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 2143 is a 4-digit pandigital prime

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=41
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
