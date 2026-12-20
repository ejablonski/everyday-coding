#include <vector>

namespace LC204 {

struct Solution
{
    /**
     * ALGORITHM EXPLANATION: Sieve of Eratosthenes
     */
    [[nodiscard]]
    static int countPrimes(int _n)
    {
        if (_n <= 2) {
            return 0;
        }

        const auto n = static_cast<std::size_t>(_n);
        // vector of int because changing value of bool takes more cycles then int
        // (it takes more memory tho)
        std::vector<int> is_prime(n + 1, 1);
        is_prime[1] = is_prime[0] = 0;

        for (std::size_t i = 3; i * i <= n; i += 2) {
            if (is_prime[i] == 1) {
                for (std::size_t j = i * i; j <= n; j += i) {
                    is_prime[j] = 0;
                }
            }
        }

        // Start with 1 because 2 will skipped in the loop below
        int ans = 1;

        // There is no need for checking for even numbers - none of them (except for 2) can't be
        // prime
        for (std::size_t i = 3; i < n; i += 2) {
            if (is_prime[i] == 1) {
                ans++;
            }
        }

        return ans;
    }
};

} // namespace LC204
