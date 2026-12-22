#include "2.even_fibonacci_numbers.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>

using namespace PE2;

TEST_CASE("Project Euler 2 - Even Fibonacci Numbers", "[ProjectEuler][2][fibonacci][divisibility]")
{
    SECTION("4000000") { REQUIRE(Solution::sumUpEven(4000000) == 4613732); }
}
