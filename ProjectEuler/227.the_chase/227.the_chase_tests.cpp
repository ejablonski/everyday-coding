#include "227.the_chase.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE227;

TEST_CASE("ProjectEuler 227 - The Chase", "[ProjectEuler][227][probability][markov-chain][linear-algebra]")
{
    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=227
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0.0);
    }
}
