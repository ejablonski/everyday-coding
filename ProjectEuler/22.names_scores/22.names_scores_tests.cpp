#include "22.names_scores.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE22;

TEST_CASE("ProjectEuler 22 - Names Scores", "[ProjectEuler][22][string][sorting][file-io]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: COLIN (938th sorted) has score 938 * 53 = 49714

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=22
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
