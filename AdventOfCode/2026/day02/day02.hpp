#pragma once

#include "aoc_utils.hpp"
#include <cstdint>
#include <cstdlib>
#include <ranges>
#include <scn/scan.h>
#include <string_view>
#include <unordered_map>

namespace AoC2026::Day02 {

struct Solution
{
    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        const char FIRST_KEY = 'r';
        const char LAST_KEY = 'v';

        std::unordered_map<char, std::int64_t> moves = {
            {'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6},
        };
        std::int64_t answer = 0;
        char prev_pos_key = FIRST_KEY;

        for (const auto curr_pos_key : aoc::trim(input)) {
            std::int64_t curr_pos_value = moves.at(curr_pos_key);
            std::int64_t prev_pos_value = moves.at(prev_pos_key);

            bool is_the_same_spot = (curr_pos_value - prev_pos_value == 0);
            bool did_overflow = curr_pos_value < prev_pos_value;

            if (is_the_same_spot || did_overflow) {
                answer += (moves.at(LAST_KEY) - prev_pos_value + curr_pos_value);
            } else {
                answer += std::abs(curr_pos_value - prev_pos_value);
            }

            prev_pos_key = curr_pos_key;
        }

        return answer;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        (void)input;
        return -1;
    }
};

} // namespace AoC2026::Day02
