#pragma once

#include "aoc_utils.hpp"
#include <algorithm>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace AoC2024::Day06 {

enum Dir
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Tile
{
private:
    std::vector<Dir> dir;

public:
    Tile() = default;

    void step_on(Dir _d) { dir.push_back(_d); }

    bool was_stepped_on() const { return !dir.empty(); }

    bool has_dir(Dir _dir) const
    {
        return was_stepped_on() && std::find(dir.begin(), dir.end(), _dir) != dir.end();
    }

    bool is_crossroad() const
    {
        auto u = std::find(dir.cbegin(), dir.cend(), UP);
        auto d = std::find(dir.cbegin(), dir.cend(), DOWN);
        auto l = std::find(dir.cbegin(), dir.cend(), LEFT);
        auto r = std::find(dir.cbegin(), dir.cend(), RIGHT);

        return (u != dir.cend() && r != dir.cend()) || (r != dir.cend() && d != dir.cend()) ||
               (d != dir.cend() && l != dir.cend()) || (l != dir.cend() && u != dir.cend());
    }
};

struct Solution
{
    static constexpr char GRD = '^'; // guard
    static constexpr char OBT = '#'; // obstacle

    [[nodiscard]]
    static std::vector<std::vector<char>> parse(std::string_view input)
    {
        std::vector<std::vector<char>> data;

        for (const auto line : aoc::lines(input, true)) {
            std::vector<char> row;
            std::istringstream lineStream{std::string{line}};
            char item = 0;

            while (lineStream >> item) {
                row.push_back(item);
            }

            data.push_back(std::move(row));
        }

        return data;
    }

    static std::pair<bool, bool> move(std::vector<std::vector<char>>& _input, Dir& _dir,
                                      std::pair<int, int>& _pos,
                                      std::vector<std::vector<Tile>>& _tiles)
    {
        bool wentOutOfTheMap = true;
        bool isInTheLoop = false;

        auto getInitialStart = [_dir, _pos]() {
            return _dir == UP || _dir == DOWN ? _pos.first : _pos.second;
        };
        auto getNextStep = [_dir, _pos](int i) {
            return _dir == UP || _dir == DOWN ? std::make_pair(i, _pos.second)
                                              : std::make_pair(_pos.first, i);
        };
        auto getNextDir = [_dir]() {
            return _dir == UP      ? RIGHT
                   : _dir == RIGHT ? DOWN
                   : _dir == DOWN  ? LEFT
                                   : UP;
        };

        const int limit = static_cast<int>(_dir == UP || _dir == DOWN ? _input.size()
                                                                      : _input[0].size());

        for (int i = getInitialStart(); _dir == UP || _dir == LEFT ? i >= 0 : i < limit;
             _dir == UP || _dir == LEFT ? i-- : i++) {
            auto nextStep = getNextStep(i);

            if (_input[nextStep.first][nextStep.second] == OBT) {
                _dir = getNextDir();
                wentOutOfTheMap = false;
                break;
            } else if (_tiles[nextStep.first][nextStep.second].has_dir(_dir)) {
                isInTheLoop = true;
                break;
            } else {
                _pos = nextStep;
                _tiles[_pos.first][_pos.second].step_on(_dir);
            }
        }

        return std::make_pair(wentOutOfTheMap, isInTheLoop);
    }

    static std::pair<int, int> get_initial_position(std::vector<std::vector<char>>& _input,
                                                    std::vector<std::vector<Tile>>& /*_tiles*/)
    {
        int h = static_cast<int>(_input.size());
        int w = static_cast<int>(_input.at(0).size());
        std::pair<int, int> pos = std::make_pair(0, 0);

        bool foundPos = false;

        for (int i = 0; i < h; i++) {
            if (foundPos) {
                break;
            }

            for (int j = 0; j < w; ++j) {
                if (_input[i][j] == GRD) {
                    pos = std::make_pair(i, j);
                    foundPos = true;
                    break;
                }
            }
        }

        return pos;
    }

    static std::pair<int, int> solve(std::vector<std::vector<char>>& _input)
    {
        int h = static_cast<int>(_input.size());
        int w = static_cast<int>(_input.at(0).size());
        std::vector<std::vector<Tile>> tiles(h, std::vector<Tile>(w));
        Dir dir = UP;
        auto initialPos = get_initial_position(_input, tiles);
        auto pos = initialPos;
        bool guardOnMap = true;

        while (guardOnMap) {
            auto m = move(_input, dir, pos, tiles);
            if (m.first) {
                guardOnMap = false;
            }
        }

        int partOne = 0;
        int partTwo = 0;
        std::set<std::pair<int, int>> potentialLoopObstacles;

        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                if (tiles[i][j].was_stepped_on()) {
                    /**
                     * Count unique tiles that guard stepped on.
                     * This is answer for part one.
                     */
                    partOne++;
                    /**
                     * Create list of tiles where placing an obstacle on one
                     * will couse guard to loop.
                     */
                    potentialLoopObstacles.insert(std::make_pair(i, j));
                }
            }
        }

        for (auto const& o : potentialLoopObstacles) {
            dir = UP;
            pos = initialPos;
            guardOnMap = true;
            bool isInTheLoop = false;
            // Create new map and add obstacle
            auto newMap = _input;
            auto newTiles = tiles;
            newMap[o.first][o.second] = OBT;

            if (o != initialPos) {
                while (!isInTheLoop && guardOnMap) {
                    switch (dir) {
                    case UP: {
                        auto m = move(newMap, dir, pos, newTiles);
                        if (m.first) {
                            guardOnMap = false;
                        }
                        if (m.second) {
                            partTwo++;
                            isInTheLoop = true;
                        }
                        break;
                    }
                    case DOWN: {
                        auto m = move(newMap, dir, pos, newTiles);
                        if (m.first) {
                            guardOnMap = false;
                        }
                        if (m.second) {
                            partTwo++;
                            isInTheLoop = true;
                        }
                        break;
                    }
                    case LEFT: {
                        auto m = move(newMap, dir, pos, newTiles);
                        if (m.first) {
                            guardOnMap = false;
                        }
                        if (m.second) {
                            partTwo++;
                            isInTheLoop = true;
                        }
                        break;
                    }
                    case RIGHT: {
                        auto m = move(newMap, dir, pos, newTiles);
                        if (m.first) {
                            guardOnMap = false;
                        }
                        if (m.second) {
                            partTwo++;
                            isInTheLoop = true;
                        }
                        break;
                    }
                    default:
                        break;
                    }
                }
            }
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

} // namespace AoC2024::Day06
