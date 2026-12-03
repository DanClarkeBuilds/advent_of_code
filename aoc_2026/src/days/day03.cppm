module;

#include <expected>
#include <ranges>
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
    namespace {
        enum class ENTITY { GROUND, FOREST };

        struct Coordinate {
            std::size_t x;
            std::size_t y;

            explicit Coordinate(const std::size_t x, const std::size_t y) : x{x}, y{y} {}
        };

        using EntityRow = std::vector<ENTITY>;
        using ExpectedRow = std::expected<EntityRow, std::string>;
        using Grid = std::vector<EntityRow>;

        using Input = std::vector<Coordinate>;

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

        Input grid_to_coordinates(const Grid &grid) {
            Input input;

            for (std::size_t y = 0; y < grid.size(); y++) {

                for (std::size_t x = 0; x < grid[y].size(); x++) {
                    if (grid[y][x] == ENTITY::FOREST) {
                        input.push_back(Coordinate(x, y));
                    }
                }
            }

            return input;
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

            return grid_to_coordinates(grid.value());
        }

        [[nodiscard]] static std::int64_t part1(const Input &) {
            // TODO: solve part 1.
            return 0;
        }

        [[nodiscard]] static std::int64_t part2(const Input &) {
            // TODO: solve part 2.
            return 0;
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
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part1).with_optional(Solution::input_path).equals(0);
    }

    TEST_CASE("day03 part2 example", "[day03]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        validate(Solution::part2).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day03 part2", "[day03][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part2).with_optional(Solution::input_path).equals(0);
    }
#endif
} // namespace aoc::day03
