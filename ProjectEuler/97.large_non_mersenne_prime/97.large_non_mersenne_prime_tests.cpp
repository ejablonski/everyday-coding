#include "97.large_non_mersenne_prime.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE97;

TEST_CASE("ProjectEuler 97 - Large Non-Mersenne Prime", "[ProjectEuler][97][modular-arithmetic][exponentiation][primes]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=97
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
