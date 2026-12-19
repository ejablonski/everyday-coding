#include <vector>

namespace LC2778 {

struct Solution
{
    [[nodiscard]]
    static int sumOfSquares(std::vector<int>& _nums)
    {
        std::size_t n = _nums.size();
        int sum = 0;

        for (std::size_t i = 1; i <= n; i++) {
            if (n % i == 0) {
                sum += _nums[i - 1] * _nums[i - 1];
            }
        }
        return sum;
    }
};

} // namespace LC2778
