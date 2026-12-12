#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <string_view>
#include <vector>

namespace AoC2024::Day09 {

struct Solution
{
    using IData = std::vector<int>;

    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        IData v;
        const auto line = aoc::trim(input);
        for (const char l : line) {
            v.push_back(static_cast<int>(l) - 48);
        }
        return v;
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto _input = parse(input);
        std::vector<int> fragmented;
        int dataIndex = 0;

        for (std::size_t i = 0; i < _input.size(); i++) {
            int size = _input[i];
            // every even index is a free space
            if (i > 0 && i % 2 != 0) {
                for (int j = 0; j < size; j++) {
                    fragmented.push_back(-1);
                }
            } else {
                for (int j = 0; j < size; j++) {
                    fragmented.push_back(dataIndex);
                }
                dataIndex++;
            }
        }

        bool isDefragmented = false;

        while (!isDefragmented) {
            auto it_l = std::find(fragmented.begin(), fragmented.end(), -1);
            auto it_r = std::find_if(fragmented.rbegin(), fragmented.rend(),
                                     [](int i) { return i != -1; })
                            .base() -
                        1;

            if (it_l > it_r) {
                isDefragmented = true;
                break;
            }

            std::iter_swap(it_l, it_r);
        }

        long long checksum = 0;

        for (long long i = 0; i < static_cast<long long>(fragmented.size()); i++) {
            if (fragmented[i] == -1) {
                break;
            }
            checksum += fragmented[i] * i;
        }

        return checksum;
    }

    [[nodiscard]]
    static long long part2(std::string_view /*input*/)
    {
        return -1;
    }
};

} // namespace AoC2024::Day09
