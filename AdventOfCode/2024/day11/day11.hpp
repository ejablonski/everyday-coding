#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace AoC2024::Day11 {

class BigNum
{
public:
    std::string number;

    BigNum(const std::string& num = "0") : number(num)
    {
        // Remove leading zeros
        number.erase(0, number.find_first_not_of('0'));
        if (number.empty()) {
            number = "0";
        }
    }

    BigNum operator||(const BigNum& other) const { return BigNum(number + other.number); }

    BigNum operator+(const BigNum& other) const
    {
        std::string result;
        int carry = 0;
        int i = static_cast<int>(number.length()) - 1;
        int j = static_cast<int>(other.number.length()) - 1;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) {
                sum += number[i--] - '0';
            }
            if (j >= 0) {
                sum += other.number[j--] - '0';
            }
            carry = sum / 10;
            result.push_back(static_cast<char>(sum % 10 + '0'));
        }

        std::reverse(result.begin(), result.end());
        return BigNum(result);
    }

    BigNum operator*(const BigNum& other) const
    {
        if (number == "0" || other.number == "0") {
            return BigNum("0");
        }

        std::string result(number.length() + other.number.length(), '0');

        for (int i = static_cast<int>(number.length()) - 1; i >= 0; --i) {
            for (int j = static_cast<int>(other.number.length()) - 1; j >= 0; --j) {
                int product = (number[i] - '0') * (other.number[j] - '0');
                int sum = product + (result[i + j + 1] - '0');
                result[i + j + 1] = static_cast<char>(sum % 10 + '0');
                result[i + j] += static_cast<char>(sum / 10);
            }
        }

        return BigNum(result);
    }

    bool operator==(const BigNum& other) const { return number == other.number; }

    friend std::ostream& operator<<(std::ostream& os, const BigNum& num)
    {
        os << num.number;
        return os;
    }

    long long length() const { return static_cast<long long>(number.size()); }
};

struct Solution
{
    using LLI = BigNum;
    using IData = std::vector<LLI>;

    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        IData data;

        for (const auto line : aoc::lines(input, true)) {
            std::istringstream iss{std::string{line}};
            std::string num;

            while (iss >> num) {
                data.emplace_back(num);
            }
        }

        return data;
    }

    [[nodiscard]]
    static long long blink(std::string_view input, int iterations)
    {
        LLI mult = BigNum("2024");
        std::vector<LLI> stones = parse(input);

        for (int i = 0; i < iterations; i++) {
            long long size = static_cast<long long>(stones.size());
            long long it = 0;

            while (it < size) {
                if (stones[it] == BigNum("0")) {
                    stones[it] = BigNum("1");
                } else if (stones[it].length() % 2 == 0) {
                    std::string s = stones[it].number;
                    stones[it] = BigNum(s.substr(0, s.size() / 2));
                    stones.insert(stones.begin() + 1 + it, BigNum(s.substr(s.size() / 2, s.size())));
                    it++;
                    size++;
                } else {
                    stones[it] = stones[it] * mult;
                }
                it++;
            }
        }

        return static_cast<long long>(stones.size());
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        return blink(input, 25);
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        return blink(input, 75);
    }
};

} // namespace AoC2024::Day11
