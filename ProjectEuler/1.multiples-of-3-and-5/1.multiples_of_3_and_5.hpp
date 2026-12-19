#include <cmath>

struct Solution
{
    [[nodiscard]]
    static long sum(long t, long d)
    {
        long n = (t - 1) / d;
        return d * (n * (n + 1)) / 2;
    }

    [[nodiscard]]
    static long sum_multiples(long n)
    {
        return sum(n, 3) + sum(n, 5) - sum(n, 15);
    }
};
