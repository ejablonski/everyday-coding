#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <limits>
#include <optional>
#include <source_location>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace aoc {

/// Reads a file from disk and normalizes CRLF ("\r\n") to LF ("\n").
/// Returns std::nullopt if the file does not exist or cannot be opened.
[[nodiscard]]
inline std::optional<std::string> read_file(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string content = std::move(buffer).str();
    std::erase(content, '\r');
    return content;
}

/// Reads an input file located next to the calling source file (e.g., "input.txt").
/// Resolves paths via std::source_location so tests work from any working directory.
[[nodiscard]]
inline std::optional<std::string>
read_input(std::string_view filename = "input.txt",
           std::source_location loc = std::source_location::current())
{
    const auto dir = std::filesystem::path(loc.file_name()).parent_path();
    return read_file(dir / filename);
}

/// Strips leading and trailing ASCII whitespace (' ', '\t', '\r', '\n').
[[nodiscard]]
constexpr std::string_view trim(std::string_view sv) noexcept
{
    constexpr std::string_view kWhitespace = " \t\r\n";
    const auto first = sv.find_first_not_of(kWhitespace);
    if (first == std::string_view::npos) {
        return {};
    }
    const auto last = sv.find_last_not_of(kWhitespace);
    return sv.substr(first, last - first + 1);
}

/// Splits text into zero-copy lines (strips trailing '\r' and a single final newline).
[[nodiscard]]
inline std::vector<std::string_view> lines(std::string_view sv, bool skip_empty = false)
{
    std::vector<std::string_view> result;
    std::size_t pos = 0;

    while (pos <= sv.size()) {
        const auto next = sv.find('\n', pos);
        const bool is_last = (next == std::string_view::npos);
        auto line = is_last ? sv.substr(pos) : sv.substr(pos, next - pos);

        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }

        if (is_last && line.empty() && !sv.empty() && sv.back() == '\n') {
            break;
        }

        if (!skip_empty || !line.empty()) {
            result.push_back(line);
        }

        if (is_last) {
            break;
        }
        pos = next + 1;
    }

    return result;
}

/// Normalizes CRLF, strips leading/trailing blank lines, and removes common leading indentation.
/// Ideal for writing nicely indented multi-line R"(...)" test fixtures.
[[nodiscard]]
inline std::string dedent(std::string_view sv)
{
    auto raw_lines = lines(sv, false);

    auto is_blank = [](std::string_view line) {
        return line.find_first_not_of(" \t") == std::string_view::npos;
    };

    std::size_t first = 0;
    while (first < raw_lines.size() && is_blank(raw_lines[first])) {
        ++first;
    }

    std::size_t last = raw_lines.size();
    while (last > first && is_blank(raw_lines[last - 1])) {
        --last;
    }

    if (first >= last) {
        return {};
    }

    std::size_t min_indent = std::numeric_limits<std::size_t>::max();
    for (std::size_t i = first; i < last; ++i) {
        if (!is_blank(raw_lines[i])) {
            const auto indent = raw_lines[i].find_first_not_of(" \t");
            min_indent = std::min(min_indent, indent);
        }
    }
    if (min_indent == std::numeric_limits<std::size_t>::max()) {
        min_indent = 0;
    }

    std::string out;
    for (std::size_t i = first; i < last; ++i) {
        if (i > first) {
            out.push_back('\n');
        }
        if (!is_blank(raw_lines[i])) {
            out.append(raw_lines[i].substr(std::min(min_indent, raw_lines[i].size())));
        }
    }
    return out;
}

/// Splits text into blank-line-separated blocks ("\n\n" or "\r\n\r\n").
[[nodiscard]]
inline std::vector<std::string_view> blocks(std::string_view sv)
{
    std::vector<std::string_view> result;
    const auto all_lines = lines(sv, false);

    const char* block_begin = nullptr;
    const char* block_end = nullptr;

    for (const auto line : all_lines) {
        if (line.empty()) {
            if (block_begin != nullptr) {
                result.emplace_back(block_begin, static_cast<std::size_t>(block_end - block_begin));
                block_begin = nullptr;
                block_end = nullptr;
            }
        } else {
            if (block_begin == nullptr) {
                block_begin = line.data();
            }
            block_end = line.data() + line.size();
        }
    }

    if (block_begin != nullptr) {
        result.emplace_back(block_begin, static_cast<std::size_t>(block_end - block_begin));
    }

    return result;
}

/// Extracts all integers of type T from arbitrary text (ignoring surrounding prose/punctuation).
template <typename T = long long>
    requires std::is_integral_v<T> && (!std::is_same_v<T, bool>)
[[nodiscard]]
inline std::vector<T> extract_ints(std::string_view sv)
{
    std::vector<T> result;
    const char* ptr = sv.data();
    const char* const end = sv.data() + sv.size();

    auto is_digit = [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; };

    while (ptr < end) {
        const bool signed_neg =
            std::is_signed_v<T> && (*ptr == '-') && (ptr + 1 < end) && is_digit(*(ptr + 1));

        if (is_digit(*ptr) || signed_neg) {
            T value{};
            auto [next, ec] = std::from_chars(ptr, end, value);
            if (ec == std::errc{}) {
                result.push_back(value);
                ptr = next;
                continue;
            }
        }
        ++ptr;
    }

    return result;
}

struct Point
{
    int r = 0;
    int c = 0;

    constexpr bool operator==(const Point&) const = default;

    [[nodiscard]]
    constexpr Point operator+(Point other) const noexcept
    {
        return {r + other.r, c + other.c};
    }

    [[nodiscard]]
    constexpr Point operator-(Point other) const noexcept
    {
        return {r - other.r, c - other.c};
    }
};

inline constexpr std::array<Point, 4> kDir4 = {{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};
inline constexpr std::array<Point, 8> kDir8 = {
    {{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}}};

/// Lightweight 2D character grid view over a multi-line AoC input string.
struct Grid
{
    std::vector<std::string_view> data;

    [[nodiscard]]
    static Grid from_input(std::string_view input)
    {
        return Grid{lines(input, true)};
    }

    [[nodiscard]]
    int rows() const noexcept
    {
        return static_cast<int>(data.size());
    }

    [[nodiscard]]
    int cols() const noexcept
    {
        return data.empty() ? 0 : static_cast<int>(data.front().size());
    }

    [[nodiscard]]
    bool empty() const noexcept
    {
        return data.empty();
    }

    [[nodiscard]]
    bool in_bounds(int r, int c) const noexcept
    {
        return r >= 0 && r < rows() && c >= 0 &&
               c < static_cast<int>(data[static_cast<std::size_t>(r)].size());
    }

    [[nodiscard]]
    bool in_bounds(Point p) const noexcept
    {
        return in_bounds(p.r, p.c);
    }

    [[nodiscard]]
    char at(int r, int c) const
    {
        return data[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
    }

    [[nodiscard]]
    char at(Point p) const
    {
        return data[static_cast<std::size_t>(p.r)][static_cast<std::size_t>(p.c)];
    }

    [[nodiscard]]
    std::string_view operator[](int r) const
    {
        return data[static_cast<std::size_t>(r)];
    }

    [[nodiscard]]
    std::optional<Point> find(char target) const noexcept
    {
        for (int r = 0; r < rows(); ++r) {
            const auto pos = data[static_cast<std::size_t>(r)].find(target);
            if (pos != std::string_view::npos) {
                return Point{r, static_cast<int>(pos)};
            }
        }
        return std::nullopt;
    }

    [[nodiscard]]
    std::vector<Point> find_all(char target) const
    {
        std::vector<Point> points;
        for (int r = 0; r < rows(); ++r) {
            const auto row = data[static_cast<std::size_t>(r)];
            for (int c = 0; c < static_cast<int>(row.size()); ++c) {
                if (row[static_cast<std::size_t>(c)] == target) {
                    points.push_back(Point{r, c});
                }
            }
        }
        return points;
    }
};

} // namespace aoc
