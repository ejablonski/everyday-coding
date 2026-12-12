#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace AoC2024::Day05 {

struct IData
{
    std::vector<std::pair<int, int>> rules;
    std::vector<std::vector<int>> updates;
};

struct Solution
{
    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        std::vector<std::pair<int, int>> rules;
        std::vector<std::vector<int>> updates;

        const auto input_blocks = aoc::blocks(input);
        if (input_blocks.size() >= 1) {
            for (const auto line : aoc::lines(input_blocks[0], true)) {
                int num1 = 0;
                int num2 = 0;
                char separator = 0;
                std::istringstream iss{std::string{line}};
                iss >> num1 >> separator >> num2;
                rules.emplace_back(num1, num2);
            }
        }

        if (input_blocks.size() >= 2) {
            for (const auto line : aoc::lines(input_blocks[1], true)) {
                std::istringstream iss{std::string{line}};
                std::string numberStr;
                std::vector<int> nums;

                while (std::getline(iss, numberStr, ',')) {
                    nums.push_back(std::stoi(numberStr));
                }

                updates.push_back(std::move(nums));
            }
        }

        return {rules, updates};
    }

    // Shamelesly stolen from reddit
    [[nodiscard]]
    static std::pair<int, int> solve(IData& _input)
    {
        int sumOne = 0;
        int sumTwo = 0;
        std::map<int, std::set<int>> rulesDict;

        for (const std::pair<int, int>& rule : _input.rules) {
            auto r = rulesDict.find(rule.first);

            if (r == rulesDict.cend()) {
                const std::set<int> v = {rule.second};
                rulesDict.insert({rule.first, v});
            } else {
                rulesDict.at(rule.first).insert(rule.second);
            }
        }

        auto comp = [rulesDict](auto a, auto b) {
            if (rulesDict.find(a) != rulesDict.cend()) {
                return rulesDict.at(a).contains(b);
            }

            return false;
        };

        for (std::vector<int> v : _input.updates) {
            if (std::is_sorted(v.begin(), v.end(), comp)) {
                sumOne += v[v.size() / 2];
            } else {
                std::sort(v.begin(), v.end(), comp);
                sumTwo += v[v.size() / 2];
            }
        }

        return std::make_pair(sumOne, sumTwo);
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto d = parse(input);
        return solve(d).first;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto d = parse(input);
        return solve(d).second;
    }
};

} // namespace AoC2024::Day05
