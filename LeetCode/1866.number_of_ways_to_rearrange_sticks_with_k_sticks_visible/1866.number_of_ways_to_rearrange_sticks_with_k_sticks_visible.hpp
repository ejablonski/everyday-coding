#include <vector>

namespace LC1866 {

struct Solution
{
    /**
     * ALGORITHM EXPLANATION: Stirling Numbers of the 1st Kind
     *
     * dp[n][k] = dp[n - 1][k - 1] + (n - 1) × dp[n - 1][k]
     */
    [[nodiscard]]
    static int rearrangeSticks(int _n, int _k)
    {
        const auto n = static_cast<std::size_t>(_n);
        const auto k = static_cast<std::size_t>(_k);
        std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(k + 1, 0));

        constexpr long long MOD = 1'000'000'007;

        dp[1][1] = 1;

        for (std::size_t i = 2; i <= n; ++i) {
            for (std::size_t j = 1; j <= k; ++j) {
                dp[i][j] = (dp[i - 1][j - 1] + static_cast<long long>(i - 1) * dp[i - 1][j]) % MOD;
            }
        }

        return static_cast<int>(dp[n][k]);
    }
};

} // namespace LC1866
