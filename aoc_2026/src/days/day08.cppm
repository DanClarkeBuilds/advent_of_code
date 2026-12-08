module;

#include <cstdint>
#include <expected>
#include <ranges>
#include <span>
#include <string>
#include <vector>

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
        std::int64_t start;
        std::size_t length;

        explicit Input(const std::string &seed, const std::string &start, const std::string &length)
            : seed(seed), start(static_cast<std::int64_t>(std::stoi(start))),
              length(static_cast<std::size_t>(std::stoi(length))) {}
    };

    namespace {
        std::string extract_value(std::string line) {
            return (line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>())
                .back();
        }

        std::string anticryptography(const Input &input) {
            std::string password = input.seed;
            const auto start = static_cast<std::size_t>(input.start);

            std::size_t i = 0;
            while (password.size() < start + input.length) {
                password += password.substr(i, i + 1) | std::views::reverse |
                            std::ranges::to<std::string>();
                i++;
            }

            return password.substr(start - 1, input.length);
        }

        std::int64_t find_origin(std::int64_t length, const std::int64_t pos) {
            std::int64_t at = 1;

            // Count appended blocks of lengths 1, 2, 3, ... until one contains pos.
            while (true) {
                if (length - 1 >= pos) {
                    // at holds the next block length. The source slice starts at 'at - 2'.
                    // Reversal maps the distance from the block's end (length - 1 - pos)
                    // to the same offset from the start of the source slice.
                    return at - 2 + length - pos - 1;
                }

                length += at++;
            }
        }

        std::string domain_expansion (const Input &input) {
            const std::int64_t start = input.start + 100000000000000LL - 1;
            const auto end = start + static_cast<std::int64_t>(input.length);
            const auto seed_length = static_cast<std::int64_t>(input.seed.size());

            std::string password;
            for (std::int64_t i : std::views::iota(start, end)) {
                while (i >= seed_length) {
                    i = find_origin(seed_length, i);
                }

                password += input.seed.at(static_cast<std::size_t>(i));
            }

            return password;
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
            return anticryptography(input);
        }

        [[nodiscard]] static std::string part2(const Input &input) {
            return domain_expansion(input);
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
        validate(Solution::part2).with(Solution::example_path).equals("edebcaac");
    }

    TEST_CASE("day08 part2", "[day08][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals("wrrdpgjdnwgsgjdn");
    }
#endif
} // namespace aoc::day08
