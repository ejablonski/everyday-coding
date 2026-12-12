#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace AoC2024::Day07 {

class BigNum
{
public:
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

    [[nodiscard]]
    const std::string& str() const
    {
        return number;
    }

private:
    std::string number;
};

struct Solution
{
    using IData = std::vector<std::pair<BigNum, std::vector<BigNum>>>;

    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        IData data;

        for (const auto line : aoc::lines(input, true)) {
            std::istringstream iss{std::string{line}};
            std::string firstNumber;
            std::vector<BigNum> numbers;

            if (iss >> firstNumber) {
                std::string num;
                while (iss >> num) {
                    numbers.emplace_back(num);
                }

                data.emplace_back(BigNum(firstNumber.substr(0, firstNumber.size() - 1)),
                                  std::move(numbers));
            }
        }

        return data;
    }

    static bool findCombination(BigNum target, const std::vector<BigNum>& numbers, int index,
                                BigNum currentResult)
    {
        if (index == static_cast<int>(numbers.size())) {
            return currentResult == target;
        }

        // Explore multiplication
        if (findCombination(target, numbers, index + 1, currentResult * numbers[index])) {
            return true;
        }

        // Explore addition
        if (findCombination(target, numbers, index + 1, currentResult + numbers[index])) {
            return true;
        }

        return false; // No combination found from this point
    }

    static bool findCombination2(BigNum target, const std::vector<BigNum>& numbers, int index,
                                 BigNum currentResult)
    {
        if (index == static_cast<int>(numbers.size())) {
            return currentResult == target;
        }

        // Explore multiplication
        if (findCombination2(target, numbers, index + 1, currentResult * numbers[index])) {
            return true;
        }

        // Explore addition
        if (findCombination2(target, numbers, index + 1, currentResult + numbers[index])) {
            return true;
        }

        // Explore the third operator
        if (findCombination2(target, numbers, index + 1, currentResult || numbers[index])) {
            return true;
        }

        return false; // No combination found from this point
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto _input = parse(input);
        BigNum partOne("0");

        for (auto const& pair : _input) {
            if (findCombination(pair.first, pair.second, 1, pair.second[0])) {
                partOne = partOne + pair.first;
            }
        }

        return std::stoll(partOne.str());
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto _input = parse(input);
        BigNum partTwo("0");

        for (auto const& pair : _input) {
            if (findCombination(pair.first, pair.second, 1, pair.second[0])) {
                partTwo = partTwo + pair.first;
            } else if (findCombination2(pair.first, pair.second, 1, pair.second[0])) {
                partTwo = partTwo + pair.first;
            }
        }

        return std::stoll(partTwo.str());
    }
};

} // namespace AoC2024::Day07
