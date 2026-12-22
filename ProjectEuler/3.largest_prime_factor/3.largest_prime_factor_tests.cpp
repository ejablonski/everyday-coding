#include "3.largest_prime_factor.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

using namespace PE3;

TEST_CASE("Project Euler 3 - Largest Prime Factor", "[ProjectEuler][3][primes]")
{
    SECTION("600851475143") { REQUIRE(Solution::largest_prime_factor(600851475143) == 6857); }
}
