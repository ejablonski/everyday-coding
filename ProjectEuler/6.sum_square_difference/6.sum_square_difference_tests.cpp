#include "6.sum_square_difference.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE6;

TEST_CASE("ProjectEuler 6 - Sum Square Difference", "[ProjectEuler][6][math][sequences][algebra]")
{
    SECTION("Target problem") { REQUIRE(Solution::difference(100) == 25164150); }
}
