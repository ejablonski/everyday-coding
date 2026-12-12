#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace AoC2024::Day04 {

struct Solution
{
    [[nodiscard]]
    static std::vector<std::vector<char>> parse(std::string_view input)
    {
        std::vector<std::vector<char>> data;

        for (const auto line : aoc::lines(input, true)) {
            std::vector<char> row;
            std::istringstream lineStream{std::string{line}};
            char item = 0;

            while (lineStream >> item) {
                row.push_back(item);
            }

            data.push_back(std::move(row));
        }

        return data;
    }

    [[nodiscard]]
    static int part_one(std::vector<std::vector<char>> const& _input, std::string const& _str)
    {
        int rows = static_cast<int>(_input.size());
        int cols = static_cast<int>(_input[0].size());
        int strLen = static_cast<int>(_str.length());
        int occurences = 0;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                if (_input[row][col] == _str[0]) {
                    for (int dr = -1; dr <= 1; ++dr) {
                        for (int dc = -1; dc <= 1; ++dc) {
                            if (dr == 0 && dc == 0) {
                                continue;
                            }

                            bool found = true;

                            for (int k = 1; k < strLen; ++k) {
                                int r = row + k * dr;
                                int c = col + k * dc;

                                if (r < 0 || r >= rows || c < 0 || c >= cols || _input[r][c] != _str[k]) {
                                    found = false;
                                    break;
                                }
                            }

                            if (found) {
                                occurences++;
                            }
                        }
                    }
                }
            }
        }

        return occurences;
    }

    [[nodiscard]]
    static int part_two(std::vector<std::vector<char>> const& _input, std::string const& _str)
    {
        int rows = static_cast<int>(_input.size()) - 2;
        int cols = static_cast<int>(_input[0].size()) - 2;
        int ans = 0;
        std::string revStr = _str;

        std::reverse(revStr.begin(), revStr.end());

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                std::string se = {_input[row][col], _input[row + 1][col + 1], _input[row + 2][col + 2]};
                std::string ne = {_input[row + 2][col], _input[row + 1][col + 1], _input[row][col + 2]};

                if ((se == _str || se == revStr) && (ne == _str || ne == revStr)) {
                    ans++;
                }
            }
        }

        return ans;
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto d = parse(input);
        return part_one(d, "XMAS");
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto d = parse(input);
        return part_two(d, "MAS");
    }
};

} // namespace AoC2024::Day04
