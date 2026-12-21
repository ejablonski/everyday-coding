#include "167.investigating_ulam_sequences.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE167;

TEST_CASE("ProjectEuler 167 - Investigating Ulam Sequences", "[ProjectEuler][167][sequences][periodicity][implementation]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: U(1,2) begins 1, 2, 3, 4, 6, 8, 11, 13, 16, 18, 26, 28, 36, 38, 47, 48, 53, 57, 62, 69, 72, 77, 82, 87, 97, 99

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=167
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
