#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace AoC2024::Day12 {

using Point = std::pair<int, int>;

class Region
{
private:
    std::set<std::pair<int, int>> fields;

    // Helper function to calculate the squared Euclidean distance between two points
    static int distanceSquared(const Point& p1, const Point& p2)
    {
        int dx = p2.first - p1.first;
        int dy = p2.second - p1.second;
        return dx * dx + dy * dy;
    }

public:
    int id;

    explicit Region(int _id) : id(_id) {}

    void add_field(int x, int y) { fields.insert(std::make_pair(x, y)); }

    int get_area() const { return static_cast<int>(fields.size()); }

    int get_perimeter() const
    {
        int p = 0;

        for (const auto& f : fields) {
            int x = f.first;
            int y = f.second;

            // Check if neighboring squares exist
            bool hasNeighborUp = fields.count({x, y + 1}) > 0;
            bool hasNeighborDown = fields.count({x, y - 1}) > 0;
            bool hasNeighborLeft = fields.count({x - 1, y}) > 0;
            bool hasNeighborRight = fields.count({x + 1, y}) > 0;

            // Add to perimeter if no neighbor in a direction
            if (!hasNeighborUp) {
                p++;
            }
            if (!hasNeighborDown) {
                p++;
            }
            if (!hasNeighborLeft) {
                p++;
            }
            if (!hasNeighborRight) {
                p++;
            }
        }

        return p;
    }

    int get_sides() const
    {
        if (fields.size() < 3) {
            return static_cast<int>(fields.size()); // 1 or 2 points don't form a closed shape
        }

        std::vector<Point> points;
        std::set<std::pair<Point, Point>> sides; // Use a set to avoid duplicate sides

        for (auto const& f : fields) {
            points.push_back(f);
        }

        for (std::size_t i = 0; i < points.size(); i++) {
            std::pair<int, int> p1 = points[i];
            std::pair<int, int> p2 =
                points[(i + 1) % points.size()]; // Connect to the next point, wrap around for the last one

            // Order the points in the pair to ensure consistent representation of a side
            if (p1 > p2) {
                std::swap(p1, p2);
            }

            // Calculate the squared distance between the points
            int distSq = distanceSquared(p1, p2);

            // Check if a side with the same distance already exists
            bool isDuplicate = false;
            for (const auto& side : sides) {
                if (distanceSquared(side.first, side.second) == distSq) {
                    isDuplicate = true;
                    break;
                }
            }

            if (!isDuplicate) {
                sides.insert({p1, p2});
            }
        }

        return static_cast<int>(sides.size());
    }

    bool contains(int x, int y) const
    {
        if (fields.empty()) {
            return false;
        }

        auto c = std::find(fields.begin(), fields.end(), std::make_pair(x, y));
        return c != fields.end();
    }
};

struct Solution
{
    using IData = std::vector<std::vector<char>>;

    [[nodiscard]]
    static IData parse(std::string_view input)
    {
        IData data;

        for (const auto line : aoc::lines(input, true)) {
            std::istringstream iss{std::string{line}};
            std::vector<char> v;
            char c = 0;

            while (iss >> c) {
                v.push_back(c);
            }

            data.push_back(std::move(v));
        }

        return data;
    }

    static bool is_in_region(int _x, int _y, std::vector<Region*> const& _regions)
    {
        bool isFree = false;

        if (_regions.empty()) {
            return false;
        }

        for (auto const* r : _regions) {
            if (r->contains(_x, _y)) {
                isFree = true;
                break;
            }
        }

        return isFree;
    }

    static void flood_fill(int _row, int _col, char _regionId, Region* _currentRegion,
                           std::vector<Region*>& _regions, const IData& _garden)
    {
        auto isAlreadyClaimed = is_in_region(_row, _col, _regions);

        if (_row < 0 || _row >= static_cast<int>(_garden.size()) || _col < 0 ||
            _col >= static_cast<int>(_garden[0].size()) || isAlreadyClaimed ||
            _regionId != _garden[_row][_col]) {
            return;
        }

        _currentRegion->add_field(_row, _col);

        flood_fill(_row + 1, _col, _regionId, _currentRegion, _regions, _garden);
        flood_fill(_row - 1, _col, _regionId, _currentRegion, _regions, _garden);
        flood_fill(_row, _col + 1, _regionId, _currentRegion, _regions, _garden);
        flood_fill(_row, _col - 1, _regionId, _currentRegion, _regions, _garden);
    }

    static std::pair<int, int> solve(const IData& _garden)
    {
        int partOne = 0;
        int partTwo = 0;
        std::vector<Region*> regions;
        int id = 0;

        for (int i = 0; i < static_cast<int>(_garden.size()); i++) {
            for (int j = 0; j < static_cast<int>(_garden[0].size()); j++) {
                if (!is_in_region(i, j, regions)) {
                    auto* r = new Region(id);
                    regions.push_back(r);
                    flood_fill(i, j, _garden[i][j], r, regions, _garden);
                    id++;
                }
            }
        }

        for (auto const* r : regions) {
            int a = r->get_area();
            int p = r->get_perimeter();
            int s = r->get_sides();

            partOne += a * p;
            partTwo += a * s;
            delete r;
        }

        return std::make_pair(partOne, partTwo);
    }

    [[nodiscard]]
    static long long part1(std::string_view input)
    {
        auto d = parse(input);
        return solve(d).first;
    }

    [[nodiscard]]
    static long long part2(std::string_view input)
    {
        auto d = parse(input);
        return solve(d).second;
    }
};

} // namespace AoC2024::Day12
