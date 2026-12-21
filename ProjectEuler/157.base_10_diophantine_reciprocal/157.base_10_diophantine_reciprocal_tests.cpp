#include "157.base_10_diophantine_reciprocal.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE157;

TEST_CASE("ProjectEuler 157 - Base-10 Diophantine Reciprocal", "[ProjectEuler][157][number-theory][diophantine][divisors]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: for n = 1, there are 20 solutions

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=157
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
