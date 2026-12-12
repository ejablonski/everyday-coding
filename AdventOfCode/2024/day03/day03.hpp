#pragma once

#include <regex>
#include <string>
#include <string_view>

namespace AoC2024::Day03 {

struct Solution
{
    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        static const std::regex mulPattern(R"(mul\((\d{1,3}),(\d{1,3})\))");

        std::string _input{input};
        std::smatch match;
        std::string::const_iterator searchStart(_input.cbegin());
        int sum = 0;

        while (std::regex_search(searchStart, _input.cend(), match, mulPattern)) {
            int num1 = std::stoi(match[1].str());
            int num2 = std::stoi(match[2].str());
            sum += num1 * num2;
            searchStart = match.suffix().first;
        }

        return sum;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        static const std::regex mulPattern(R"(mul\((\d{1,3}),(\d{1,3})\))");
        static const std::regex doPattern(R"(do\(\))");
        static const std::regex dontPattern(R"(don't\(\))");

        std::string _input{input};
        std::smatch mulMatch;
        std::smatch match;
        std::string::const_iterator searchStart(_input.cbegin());
        int sum = 0;
        bool mulEnabled = true; // mul instructions are enabled by default

        while (std::regex_search(searchStart, _input.cend(), mulMatch, mulPattern)) {
            if (std::regex_search(searchStart, mulMatch.prefix().second, match, doPattern)) {
                mulEnabled = true;
            } else if (std::regex_search(searchStart, mulMatch.prefix().second, match, dontPattern)) {
                mulEnabled = false;
            }

            if (mulEnabled) {
                int num1 = std::stoi(mulMatch[1].str());
                int num2 = std::stoi(mulMatch[2].str());
                sum += num1 * num2;
            }

            searchStart = mulMatch.suffix().first;
        }

        return sum;
    }
};

} // namespace AoC2024::Day03
