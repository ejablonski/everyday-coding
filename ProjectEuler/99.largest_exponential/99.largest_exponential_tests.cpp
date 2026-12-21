#include "99.largest_exponential.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE99;

TEST_CASE("ProjectEuler 99 - Largest Exponential", "[ProjectEuler][99][math][logarithms][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: 632382^518061 > 519432^525806

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=99
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
