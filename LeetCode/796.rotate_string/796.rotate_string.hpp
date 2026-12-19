#include <algorithm>
#include <string>

namespace LC796 {

struct Solution
{
    [[nodiscard]] static bool rotateString(std::string _s, std::string _goal) noexcept
    {
        for (std::size_t i{}; i < _s.size(); i++) {
            std::ranges::rotate(_s, _s.begin() + 1);
            if (std::ranges::equal(_goal, _s)) {
                return true;
            }
        }

        return false;
    }
};

} // namespace LC796
