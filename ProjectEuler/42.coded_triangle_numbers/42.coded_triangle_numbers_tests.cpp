#include "42.coded_triangle_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE42;

TEST_CASE("ProjectEuler 42 - Coded Triangle Numbers", "[ProjectEuler][42][string][triangular-numbers][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: SKY has value 55 = t_10

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=42
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
