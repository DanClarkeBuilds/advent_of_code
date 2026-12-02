module;

#include <cstddef>
#include <cstdint>
#include <expected>
#include <map>
#include <ranges>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day01;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day01 {
    using Input = std::vector<std::int64_t>;
    using Frequencies = std::map<std::int64_t, std::int64_t>;
    using Pair = std::pair<std::int64_t, std::int64_t>;

    namespace {
        std::expected<std::int64_t, std::string> parse_id(const std::string &id) {
            try {
                std::size_t consumed = 0;
                const auto value = std::stoll(id, &consumed);
                if (consumed != id.size()) {
                    return std::unexpected("Invalid ID: '" + id + "'");
                }
                return value;
            } catch (const std::invalid_argument &) {
                return std::unexpected("Invalid ID: '" + id + "'");
            } catch (const std::out_of_range &) {
                return std::unexpected("ID out of range: '" + id + "'");
            }
        }

        template <class Comp>
        std::int64_t product_by_frequency(const Input &input, const Comp comp,
                                          const std::size_t n) {
            return input |
                   reduce(Frequencies{},
                          [](Frequencies acc, const std::int64_t id) {
                              ++acc[id];
                              return acc;
                          }) |
                   std::ranges::to<std::vector<Pair>>() | sorted(comp, &Pair::second) |
                   std::views::take(n) | product(&Pair::first);
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day01.txt";
        static constexpr auto example_path = "examples/day01.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            return lines | std::views::transform(parse_id) | collect_expected<Input>();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            return product_by_frequency(input, std::ranges::greater{}, 3);
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) {
            return product_by_frequency(input, std::ranges::less{}, 3);
        }
    };

#ifdef AOC_TESTING
    namespace {
        const auto validate = aoc::test::Validator(Solution::parse);
    }

    TEST_CASE("day01 part1 example", "[day01]") {
        validate(Solution::part1).with(Solution::example_path).equals(186276);
    }

    TEST_CASE("day01 part1", "[day01][input]") {
        validate(Solution::part1).with_optional(Solution::input_path).equals(122120325);
    }

    TEST_CASE("day01 part2 example", "[day01]") {
        validate(Solution::part2).with(Solution::example_path).equals(193050);
    }

    TEST_CASE("day01 part2", "[day01][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(134809948);
    }

    TEST_CASE("day01 rejects junk data", "[day01]") {
        const auto input = Solution::parse(std::vector<std::string>{"57", "junk", "76"});
        REQUIRE_FALSE(input.has_value());
        CHECK(input.error() == "Invalid ID: 'junk'");
    }
#endif
} // namespace aoc::day01
