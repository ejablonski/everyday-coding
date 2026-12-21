#include "23.non_abundant_sums.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE23;

TEST_CASE("ProjectEuler 23 - Non-Abundant Sums", "[ProjectEuler][23][math][number-theory][divisors]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: smallest abundant number is 12; smallest sum of two abundant numbers is 24

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=23
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
