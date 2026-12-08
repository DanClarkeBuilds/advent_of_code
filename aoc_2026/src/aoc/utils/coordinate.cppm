module;

#include <cmath>
#include <compare>
#include <format>
#include <chrono>
#include <utility>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.utils.coordinate;

export namespace aoc {
    struct Coordinate {
        int x;
        int y;

        explicit Coordinate(const int x, const int y) : x{x}, y{y} {}

        auto operator<=>(const Coordinate &) const = default;

        Coordinate operator~() const { return Coordinate(this->y, -this->x); }

        Coordinate operator|(const Coordinate & rhs) const {
            return Coordinate(
                static_cast<int>(std::floor((this->x + rhs.x) / 2)),
                static_cast<int>(std::floor((this->y + rhs.y) / 2))
            );
        }

        Coordinate operator-(const Coordinate &other) const { return Coordinate{*this} -= other; }

        Coordinate &operator+=(const Coordinate &other) {
            x += other.x;
            y += other.y;
            return *this;
        }

        Coordinate &operator-=(const Coordinate &other) {
            x -= other.x;
            y -= other.y;
            return *this;
        }

        Coordinate operator+(const Coordinate &other) const { return Coordinate{*this} += other; }
    };
}

export template <>
struct std::formatter<aoc::Coordinate, char>
    : std::formatter<std::pair<int, int>, char> {
    auto format(const aoc::Coordinate &point, auto &ctx) const {
        return std::formatter<std::pair<int, int>, char>::format(
            std::pair{point.x, point.y}, ctx);
    }
};