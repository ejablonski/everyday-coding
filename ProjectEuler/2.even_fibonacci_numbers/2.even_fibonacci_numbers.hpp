namespace PE2 {
struct Solution
{
    [[nodiscard]] static unsigned long long int sumUpEven(unsigned long long int n) noexcept
    {
        unsigned long long int term_1 = 1;
        unsigned long long int term_2 = 1;
        unsigned long long int next_term = 0;
        unsigned long long int result = 0;

        while (next_term <= n) {
            if ((next_term % 2) == 0) {
                result += next_term;
            }

            next_term = term_1 + term_2;
            term_2 = term_1;
            term_1 = next_term;
        }

        return result;
    }
};
} // namespace PE2
