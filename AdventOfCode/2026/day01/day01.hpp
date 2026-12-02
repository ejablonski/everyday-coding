#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <functional>
#include <ranges>
#include <scn/scan.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace AoC2026::Day01 {

struct Solution
{
    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        std::unordered_map<long long, long long> nums{};

        for (const auto line : aoc::lines(input, true)) {
            long long num = std::stoll(std::string{line});

            if (nums.contains(num)) {
                nums.at(num)++;
            } else {
                nums.insert({num, 1});
            }
        }

        std::vector<std::pair<long long, long long>> sorted(nums.begin(), nums.end());
        std::ranges::sort(sorted, std::greater{}, &std::pair<long long, long long>::second);

        auto answer = std::ranges::fold_left(sorted | std::views::take(3) | std::views::keys, 1,
                                             std::multiplies<>{});

        return answer;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        std::unordered_map<long long, long long> nums{};

        for (const auto line : aoc::lines(input, true)) {
            long long num = std::stoll(std::string{line});

            if (nums.contains(num)) {
                nums.at(num)++;
            } else {
                nums.insert({num, 1});
            }
        }

        std::vector<std::pair<long long, long long>> sorted(nums.begin(), nums.end());
        std::ranges::sort(sorted, {}, &std::pair<long long, long long>::second);

        auto answer = std::ranges::fold_left(sorted | std::views::take(3) | std::views::keys, 1,
                                             std::multiplies<>{});

        return answer;
    }
};

} // namespace AoC2026::Day01
