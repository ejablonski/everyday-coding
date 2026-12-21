#include "229.four_representations_using_squares.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE229;

TEST_CASE("ProjectEuler 229 - Four Representations Using Squares", "[ProjectEuler][229][number-theory][sieve][quadratic-forms]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 3600 is the smallest number with all four representations

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=229
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
