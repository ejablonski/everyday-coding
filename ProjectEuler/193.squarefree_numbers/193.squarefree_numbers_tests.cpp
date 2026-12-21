#include "193.squarefree_numbers.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE193;

TEST_CASE("ProjectEuler 193 - Squarefree Numbers", "[ProjectEuler][193][number-theory][mobius][inclusion-exclusion]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: squarefree numbers start 1, 2, 3, 5, 6, 7, 10, 11

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=193
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
