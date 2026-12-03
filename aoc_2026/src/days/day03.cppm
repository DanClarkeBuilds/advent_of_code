module;

#include <algorithm>
#include <cmath>
#include <expected>
#include <numbers>
#include <ranges>
#include <set>
#include <span>
#include <string>
#include <vector>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day03;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day03 {
    struct Coordinate {
        int x;
        int y;

        explicit Coordinate(const int x, const int y) : x{x}, y{y} {}

        auto operator<=>(const Coordinate &) const = default;

        Coordinate operator~() const { return Coordinate(this->y, -this->x); }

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

    struct Input {
        std::vector<Coordinate> coordinates;
        std::vector<unsigned char> occupied;
        std::size_t width, height;

        explicit Input(const std::size_t width, const std::size_t height)
            : width(width), height(height) {
            occupied.resize(width * height);
        }

        bool is_tree(const Coordinate &p) const {
            const auto x = static_cast<std::size_t>(p.x);
            const auto y = static_cast<std::size_t>(p.y);
            return x < width && y < height && occupied[y * width + x] != 0;
        };
    };

    namespace {
        enum class ENTITY { GROUND, FOREST };

        using EntityRow = std::vector<ENTITY>;
        using ExpectedRow = std::expected<EntityRow, std::string>;
        using Grid = std::vector<EntityRow>;

        namespace dsl = lexy::dsl;

        struct RowParser {
            static constexpr auto forest_sym =
                lexy::symbol_table<ENTITY>.map<'.'>(ENTITY::GROUND).map<'#'>(ENTITY::FOREST);

            static constexpr auto rule = dsl::terminator(dsl::eol).list(dsl::symbol<forest_sym>);

            static constexpr auto value = lexy::as_list<EntityRow>;
        };

        ExpectedRow parse_grid(const std::string &line) {
            const lexy::string_input input(line.data(), line.size());

            auto result = lexy::parse<RowParser>(input, lexy::noop);
            if (!result) {
                return std::unexpected("Expected a vector of entities");
            }

            return std::move(result).value();
        }

        Input grid_to_input(const Grid &grid) {
            Input input(grid[0].size(), grid.size());

            for (std::size_t y = 0; y < grid.size(); y++) {
                for (std::size_t x = 0; x < grid[y].size(); x++) {
                    if (grid[y][x] == ENTITY::FOREST) {
                        input.coordinates.push_back(
                            Coordinate(static_cast<int>(x), static_cast<int>(y)));
                        input.occupied[y * input.width + x] = 1;
                    }
                }
            }

            std::ranges::sort(input.coordinates);
            return input;
        }

        template <class Window> std::int64_t find_squares(const Input &input, Window in_window) {
            auto total = 0;

            for (auto a : input.coordinates) {
                for (auto b : input.coordinates) {
                    const auto edge = b - a;
                    if (!in_window(edge)) {
                        continue;
                    }

                    const auto c = a + ~edge;
                    const auto d = b + c - a;

                    if (input.is_tree(c) && input.is_tree(d)) {
                        ++total;
                    }
                }
            }

            return total;
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day03.txt";
        static constexpr auto example_path = "examples/day03.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            const auto grid = lines | std::views::transform(parse_grid) | collect_expected<Grid>();
            if (!grid) {
                return std::unexpected("Expected a valid grid");
            }

            return grid_to_input(grid.value());
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            return find_squares(input,
                                [](const Coordinate &edge) { return edge.x == 0 && edge.y > 0; });
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) {
            return find_squares(input,
                                [](const Coordinate &edge) { return edge.y > 0 && edge.x <= 0; });
        }
    };

#ifdef AOC_TESTING
    namespace {
        const auto validate = aoc::test::Validator(Solution::parse);
    }

    TEST_CASE("day03 part1 example", "[day03]") {
        validate(Solution::part1).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day03 part1", "[day03][input]") {
        validate(Solution::part1).with_optional(Solution::input_path).equals(273);
    }

    TEST_CASE("day03 part2 example", "[day03]") {
        validate(Solution::part2).with(Solution::example_path).equals(6);
    }

    TEST_CASE("day03 part2", "[day03][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(972);
    }
#endif
} // namespace aoc::day03
