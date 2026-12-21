#include "131.prime_cube_partnership.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE131;

TEST_CASE("ProjectEuler 131 - Prime Cube Partnership", "[ProjectEuler][131][primes][number-theory][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 4 such primes below 100 (e.g., p = 19, n = 8)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=131
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
