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

export module aoc.day08;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day08 {
    struct Input {
        std::string seed;
        std::size_t start;
        std::size_t length;

        explicit Input(const std::string &seed, const std::string &start, const std::string &length)
            : seed(seed), start(static_cast<std::size_t>(std::stoi(start))),
              length(static_cast<std::size_t>(std::stoi(length))) {}
    };

    namespace {
        std::string extract_value(std::string line) {
            return (line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>())
                .back();
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day08.txt";
        static constexpr auto example_path = "examples/day08.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            if (lines.size() > 3) {
                return std::unexpected("Input is longer than expected");
            }

            return Input(extract_value(lines[0]), extract_value(lines[1]), extract_value(lines[2]));
        }

        [[nodiscard]] static std::string part1(const Input &input) {
            std::string password = input.seed;

            std::size_t i = 0;
            while (password.size() < input.start + input.length) {
                password += password.substr(i, i + 1) | std::views::reverse |
                            std::ranges::to<std::string>();
                i++;
            }

            return password.substr(input.start - 1, input.length);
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

    TEST_CASE("day08 part1 example", "[day08]") {
        validate(Solution::part1).with(Solution::example_path).equals("dceacbed");
    }

    TEST_CASE("day08 part1", "[day08][input]") {
        validate(Solution::part1).with_optional(Solution::input_path).equals("sgpnwrsgjdgpdrsg");
    }

    TEST_CASE("day08 part2 example", "[day08]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        // validate(Solution::part2).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day08 part2", "[day08][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        // validate(Solution::part2).with_optional(Solution::input_path).equals(0);
    }
#endif
} // namespace aoc::day08
