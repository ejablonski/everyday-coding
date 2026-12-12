#pragma once

#include "aoc_utils.hpp"
#include <cstdlib>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace AoC2024::Day02 {

struct Solution
{
    [[nodiscard]]
    static std::vector<std::vector<int>> parse(std::string_view input)
    {
        std::vector<std::vector<int>> data;

        for (const auto line : aoc::lines(input, true)) {
            std::vector<int> row;
            std::istringstream lineStream{std::string{line}};
            int item = 0;

            while (lineStream >> item) {
                row.push_back(item);
            }

            data.push_back(std::move(row));
        }

        return data;
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto _input = parse(input);
        int safeReportsCount = 0;

        for (auto& d : _input) {
            bool incr = false;
            bool decr = false;
            bool isSafe = true;

            for (int i = 0; i < static_cast<int>(d.size()) - 1; i++) {
                int val = d[i] - d[i + 1];

                if (val < 0) {
                    incr = true;
                } else {
                    decr = true;
                }

                if (val == 0 || (incr && decr) || std::abs(val) > 3) {
                    isSafe = false;
                }
            }

            if (isSafe) {
                safeReportsCount++;
            }
        }

        return safeReportsCount;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto _input = parse(input);
        int safeReportsCount = 0;

        for (auto& d : _input) {
            bool incr = false;
            bool decr = false;
            bool dumpened = false;
            bool safe = true;

            for (int i = 0; i < static_cast<int>(d.size()) - 1; i++) {
                int val = d[i] - d[i + 1];

                if (val < 0) {
                    incr = true;
                } else {
                    decr = true;
                }

                if (val == 0 || (incr && decr) || std::abs(val) > 3) {
                    safe = false;
                }

                if (!safe && !dumpened) {
                    if (i + 1 == static_cast<int>(d.size())) {
                        safe = true;
                        break;
                    }

                    incr = val < 0;
                    decr = !incr;

                    safe = true;
                    dumpened = true;

                    d.erase(d.begin() + i);
                    i--;
                }
            }

            if (safe) {
                safeReportsCount++;
            }
        }

        return safeReportsCount;
    }
};

} // namespace AoC2024::Day02
