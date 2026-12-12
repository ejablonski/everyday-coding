#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace AoC2024::Day01 {

struct Solution
{
    [[nodiscard]]
    static std::pair<std::vector<int>, std::vector<int>> parse(std::string_view input)
    {
        std::vector<int> c1;
        std::vector<int> c2;

        for (const auto line : aoc::lines(input, true)) {
            std::istringstream lineStream{std::string{line}};
            int n1 = 0;
            int n2 = 0;
            if (lineStream >> n1 >> n2) {
                c1.push_back(n1);
                c2.push_back(n2);
            }
        }

        return {c1, c2};
    }

    [[nodiscard]]
    static std::pair<int, int> solve(std::pair<std::vector<int>, std::vector<int>>& _data)
    {
        std::sort(_data.first.begin(), _data.first.end());
        std::sort(_data.second.begin(), _data.second.end());

        int totalDistance = 0;
        int totalSimilarity = 0;

        for (std::size_t i = 0; i < _data.first.size(); i++) {
            int num = _data.first[i];

            totalSimilarity += num * static_cast<int>(std::count(_data.second.begin(), _data.second.end(), num));
            totalDistance += std::abs(_data.first[i] - _data.second[i]);
        }

        return std::make_pair(totalDistance, totalSimilarity);
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto data = parse(input);
        return solve(data).first;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto data = parse(input);
        return solve(data).second;
    }
};

} // namespace AoC2024::Day01
