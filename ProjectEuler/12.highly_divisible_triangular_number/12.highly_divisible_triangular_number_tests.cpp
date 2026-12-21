#include "12.highly_divisible_triangular_number.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE12;

TEST_CASE("ProjectEuler 12 - Highly Divisible Triangular Number", "[ProjectEuler][12][math][number-theory][divisors]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 7th triangle number is 28 with 6 divisors (> 5)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=12
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
