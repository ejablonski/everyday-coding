#include "13.large_sum.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE13;

TEST_CASE("ProjectEuler 13 - Large Sum", "[ProjectEuler][13][big-integer][math][digits]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=13
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
