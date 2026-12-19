#include <vector>

namespace LC118 {

struct Solution
{
    static std::vector<std::vector<int>> generate(int _rows)
    {
        const auto rows = static_cast<std::size_t>(_rows);
        std::vector<std::vector<int>> triangle(rows);

        for (std::size_t i = 0; i < rows; i++) {
            triangle[i].resize(i + 1, 1);

            for (std::size_t j = 1; j < i; j++) {
                triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
            }
        }

        return triangle;
    }
};

} // namespace LC118
