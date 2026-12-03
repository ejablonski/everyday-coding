#pragma once

#include "aoc_utils.hpp"
#include <cstdint>
#include <cstdlib>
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
                if (forest[i][j] == TREE_CHAR) {
                    // Find all indexes of trees in this row
                    auto trees_idxes =
                        std::views::iota(std::min(j + 1, static_cast<int>(forest[i].size())),
                                         static_cast<int>(forest[i].size())) |
                        std::views::filter([&](auto idx) { return forest[i][idx] == TREE_CHAR; }) |
                        std::ranges::to<std::vector>();

                    for (const auto idx : trees_idxes) {
                        int side_len = idx - j;

                        if (i + side_len > forest.rows() - 1) {
                            continue;
                        }

                        if (forest[i + side_len][j] == TREE_CHAR &&
                            forest[i + side_len][j + side_len] == TREE_CHAR) {
                            answer++;
                        }
                    }
                }
            }
        }

        return answer;
    }

    [[nodiscard]]
    static std::int64_t part2(std::string_view input)
    {
        (void)input;
        return -1;
    }
};

} // namespace AoC2026::Day03
