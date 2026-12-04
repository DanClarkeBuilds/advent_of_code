module;

#include <algorithm>
#include <expected>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day04;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day04 {
    using Input = std::span<const std::string>;

    namespace {
        bool has_homogeneous_columns(const std::string_view barcode, const std::size_t width) {
            for (std::size_t column = 0; column < width && column < barcode.size(); ++column) {
                char expected = '?';

                for (std::size_t i = column; i < barcode.size(); i += width) {
                    const char ch = barcode[i];
                    if (ch == '?') {
                        continue;
                    }
                    if (expected != '?' && ch != expected) {
                        return false;
                    }
                    expected = ch;
                }
            }

            return true;
        }

        std::int64_t process_barcode(const std::int64_t acc, const std::string &barcode) {
            for (std::size_t width = 1; width < barcode.size(); ++width) {
                if (has_homogeneous_columns(barcode, width)) {
                    return acc + static_cast<std::int64_t>(width);
                }
            }

            return acc + static_cast<std::int64_t>(barcode.size());
        };
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day04.txt";
        static constexpr auto example_path = "examples/day04.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            return lines;
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            return input | reduce(0, process_barcode);
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) {
            return process_barcode(0, input | std::views::join | std::ranges::to<std::string>());
        }
    };

#ifdef AOC_TESTING
    namespace {
        const auto validate = aoc::test::Validator(Solution::parse);
    }

    TEST_CASE("day04 part1 example", "[day04]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part1).with(Solution::example_path).equals(16);
    }

    TEST_CASE("day04 part1", "[day04][input]") {
        validate(Solution::part1).with_optional(Solution::input_path).equals(8001);
    }

    TEST_CASE("day04 part2 example", "[day04]") {
        validate(Solution::part2).with(Solution::example_path).equals(29);
    }

    TEST_CASE("day04 part2", "[day04][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(1597);
    }
#endif
} // namespace aoc::day04
