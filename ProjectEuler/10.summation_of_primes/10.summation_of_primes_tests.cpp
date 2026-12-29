#include "10.summation_of_primes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE10;

TEST_CASE("ProjectEuler 10 - Summation of Primes",
          "[ProjectEuler][10][primes][sieve][number-theory]")
{
    SECTION("Target problem") { REQUIRE(142913828922 == Solution::solve(2000000)); }
}
