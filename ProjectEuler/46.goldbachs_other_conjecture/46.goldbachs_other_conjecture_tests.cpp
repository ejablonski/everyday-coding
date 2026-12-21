#include "46.goldbachs_other_conjecture.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE46;

TEST_CASE("ProjectEuler 46 - Goldbach's Other Conjecture", "[ProjectEuler][46][primes][number-theory][math]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=46
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
