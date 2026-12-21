#include "37.truncatable_primes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE37;

TEST_CASE("ProjectEuler 37 - Truncatable Primes", "[ProjectEuler][37][primes][digits][number-theory]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=37
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
