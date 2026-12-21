#include "36.double_base_palindromes.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE36;

TEST_CASE("ProjectEuler 36 - Double-base Palindromes", "[ProjectEuler][36][palindrome][bit-manipulation][math]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 585 = 1001001001_2 is palindromic in both bases

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=36
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
