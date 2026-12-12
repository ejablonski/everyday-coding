#pragma once

#include "aoc_utils.hpp"
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace AoC2024::Day08 {

struct IData
{
    std::vector<std::vector<char>> map;
};

struct Solution
{
    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        std::vector<std::vector<char>> map;

        for (const auto line : aoc::lines(input, true)) {
            char c = 0;
            std::vector<char> row;
            std::istringstream iss{std::string{line}};

            for (std::size_t i = 0; i < line.size(); ++i) {
                iss >> c;
                row.push_back(c);
            }

            map.push_back(std::move(row));
        }

        return {map};
    }

    [[nodiscard]]
    static int solve(IData& /*_input*/)
    {
        int ans = 0;
        return ans;
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto d = parse(input);
        return solve(d);
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto d = parse(input);
        return solve(d);
    }
};

} // namespace AoC2024::Day08
