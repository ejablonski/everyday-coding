#include "5.smallest_multiple.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE5;

TEST_CASE("ProjectEuler 5 - Smallest Multiple", "[ProjectEuler][5][lcm][gcd][number-theory]")
{
    SECTION("Target problem") { REQUIRE(Solution::solve() == 232792560); }
}
