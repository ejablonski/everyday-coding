#include "31.coin_sums.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE31;

TEST_CASE("ProjectEuler 31 - Coin Sums", "[ProjectEuler][31][dynamic-programming][combinatorics][coin-change]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=31
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
