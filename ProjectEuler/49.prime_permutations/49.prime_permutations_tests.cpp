#include "49.prime_permutations.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE49;

TEST_CASE("ProjectEuler 49 - Prime Permutations", "[ProjectEuler][49][primes][permutations][number-theory]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 1487, 4817, 8147 (step 3330)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=49
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
