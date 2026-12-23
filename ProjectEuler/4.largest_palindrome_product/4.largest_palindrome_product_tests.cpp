#include "4.largest_palindrome_product.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE4;

TEST_CASE("ProjectEuler 4 - Largest Palindrome Product",
          "[ProjectEuler][4][palindrome][brute-force][math]")
{
    SECTION("test_1") { REQUIRE(101101 == Solution::solve(101110)); }

    SECTION("test_2") { REQUIRE(793397 == Solution::solve(800000)); }

    SECTION("test_3") { REQUIRE(906609 == Solution::solve(999999)); }
}
