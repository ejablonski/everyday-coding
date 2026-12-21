#include "56.powerful_digit_sum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE56;

TEST_CASE("ProjectEuler 56 - Powerful Digit Sum", "[ProjectEuler][56][big-integer][digits][math]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=56
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
