#include "19.counting_sundays.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE19;

TEST_CASE("ProjectEuler 19 - Counting Sundays", "[ProjectEuler][19][calendar][simulation][implementation]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=19
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
