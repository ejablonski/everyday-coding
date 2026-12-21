#include "4.largest_palindrome_product.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE4;

TEST_CASE("ProjectEuler 4 - Largest Palindrome Product", "[ProjectEuler][4][palindrome][brute-force][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: largest palindrome from two 2-digit numbers is 9009 = 91 * 99

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=4
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
