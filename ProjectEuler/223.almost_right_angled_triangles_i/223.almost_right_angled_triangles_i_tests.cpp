#include "223.almost_right_angled_triangles_i.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace PE223;

TEST_CASE("ProjectEuler 223 - Almost Right-angled Triangles I", "[ProjectEuler][223][geometry][number-theory][pythagorean-triples]")
{
    // --- Official Markdown Examples (parameterize Solution::solve as needed) ---
    // Statement example: smallest barely acute triangle is (1,1,1)

    SECTION("Target problem")
    {
        // Submit your result at https://projecteuler.net/problem=223
        // Replace the line below once you verify your helper/target tests.
        REQUIRE(Solution::solve() == 0);
    }
}
