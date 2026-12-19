#pragma once

#include "aoc_utils.hpp"
#include <cstdint>
#include <ranges>
#include <scn/scan.h>
#include <string_view>

namespace AoC2026::Day03 {

struct Solution
{
    char TREE_CHAR = '#';

    [[nodiscard]]
    constexpr std::int64_t part1(std::string_view input) const
    {
        const auto forest = aoc::Grid::from_input(input);
        std::int64_t answer = 0;

        // Going through forest without right and bottom boundaries (can't make a square from these
        // trees)
        for (int i = 0; i <= forest.rows() - 1; i++) {
            for (int j = 0; j <= forest.cols() - 1; j++) {
                if (forest.at(i, j) == TREE_CHAR) {
                    // Find all indexes of trees in this row
                    auto trees_idxes =
                        std::views::iota(std::min(j + 1, static_cast<int>(forest[i].size())),
                                         static_cast<int>(forest[i].size())) |
                        std::views::filter([&](auto idx) { return forest.at(i, idx) == TREE_CHAR; }) |
                        std::ranges::to<std::vector>();

                    for (const auto idx : trees_idxes) {
                        int side_len = idx - j;

                        if (i + side_len > forest.rows() - 1) {
                            continue;
                        }

                        if (forest.at(i + side_len, j) == TREE_CHAR &&
                            forest.at(i + side_len, j + side_len) == TREE_CHAR) {
                            answer++;
                        }
                    }
                }
            }
        }

        return answer;
    }

    [[nodiscard]]
    constexpr std::int64_t part2(std::string_view input) const
    {
        const auto forest = aoc::Grid::from_input(input);
        std::int64_t answer = 0;

        // Going through forest without right and bottom boundaries (can't make a square from these
        // trees)
        for (int i = 0; i <= forest.rows() - 2; i++) {
            for (int j = 0; j <= forest.cols() - 2; j++) {
                if (forest.at(i, j) == TREE_CHAR) {
                    int potential_max_side_len =
                        std::max(std::abs(i - forest.rows()), std::abs(j - forest.cols()));

                    for (int length = potential_max_side_len; length > 0; length--) {
                        for (int rotation = 0; rotation < length; rotation++) {
                            // Check for potential vertices of a square (TREE_CHAR).
                            // We don't know by how much degrees this potential square
                            // is rotated so we need to check every possible rotation with vertex A
                            // (forest[i][j]) as a pivot point.
                            //
                            // A . . . B
                            // . . . . .
                            // . . . . .
                            // . . . . .
                            // C . . . D
                            //
                            // Square aboce rotated by 1:
                            //
                            // . A . . .
                            // . . . . B
                            // . . . . .
                            // C . . . .
                            // . . . D .
                            //
                            // Good example:
                            //
                            // . . . . .
                            // . . . . .
                            // . . A . B
                            // . . . . .
                            // . . C . D
                            //
                            // . . . . .
                            // . . . . .
                            // . . . A .
                            // . . C . B
                            // . . . D .
                            //
                            // There is a need for a bounds check (potential square can be rotated
                            // in such way that some of the vertices goes out of the array).
                            // There is a need to check if potential square is not rotated more then
                            // 90 degress to avoid counting the same square twice.

                            int vbx = i + rotation;
                            int vby = j + length - rotation;
                            int vcx = i + length - rotation;
                            int vcy = j - rotation;
                            int vdx = i + length;
                            int vdy = vby - rotation;

                            if (vcx < i + 1) {
                                break;
                            }

                            if (!forest.in_bounds(vbx, vby) || !forest.in_bounds(vcx, vcy) ||
                                !forest.in_bounds(vdx, vdy)) {
                                continue;
                            }

                            bool vb = (forest.at(vbx, vby) == TREE_CHAR);
                            bool vc = (forest.at(vcx, vcy) == TREE_CHAR);
                            bool vd = (forest.at(vdx, vdy) == TREE_CHAR);

                            if (vb && vc && vd) {
                                answer++;
                            }
                        }
                    }
                }
            }
        }

        return answer;
    }
};

} // namespace AoC2026::Day03
