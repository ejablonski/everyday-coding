#pragma once

#include <cmath>
#include <cstdint>
#include <vector>

namespace PE7 {

struct Solution
{
    [[nodiscard]] static std::vector<std::uint64_t> sieve(std::uint64_t n) noexcept
    {
        // 0 and 1 are not primes so 'false' them right away
        std::vector<bool> primes_b{false, false};

        for (std::uint64_t i = 2; i <= n; i++) {
            primes_b.push_back(true);
        }

        // Eratosthenes sieve
        for (std::size_t i = 0; i <= static_cast<std::size_t>(std::trunc(std::sqrt(n))); i++) {
            if (primes_b[i]) // Check only numbers that hasn't been crossed out
            {
                bool is_prime = true; // Check if current i is a prime

                for (std::uint64_t j = 2; j <= i; j++) {
                    if (i % j == 0 && i != j) {
                        is_prime = false;
                        break;
                    }
                }

                if (is_prime) {
                    primes_b[i] = true;
                    primes_b[i * i] = false;

                    for (std::uint64_t k = 1; (i * i) + (i * k) <= n; k++) {
                        primes_b[(i * i) + (i * k)] = false;
                    }
                } else {
                    primes_b[i] = false;
                }
            }
        }

        // Create a vector of prime numbers and return it
        std::vector<std::uint64_t> primes_l;

        for (std::uint64_t i = 0; i < primes_b.size(); i++) {
            if (primes_b[i]) {
                primes_l.push_back(i);
            }
        }

        return primes_l;
    }

    [[nodiscard]] static std::uint64_t solve(std::uint64_t _n) noexcept
    {
        std::vector<std::uint64_t> primes = Solution::sieve(500000);
        return primes[_n - 1];
    }
};

} // namespace PE7
