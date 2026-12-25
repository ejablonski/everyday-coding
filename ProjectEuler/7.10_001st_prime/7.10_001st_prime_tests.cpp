#include "7.10_001st_prime.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE7;

TEST_CASE("ProjectEuler 7 - 10 001st Prime", "[ProjectEuler][7][primes][sieve][number-theory]")
{
    SECTION("Target problem") { REQUIRE(Solution::solve(10001) == 104743); }
}
