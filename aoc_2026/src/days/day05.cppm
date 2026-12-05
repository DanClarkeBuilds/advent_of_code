module;

#include <algorithm>
#include <cmath>
#include <expected>
#include <iostream>
#include <span>
#include <sstream>
#include <string>
#include <vector>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day05;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day05 {

        struct Button {
            virtual ~Button() = default;

            virtual std::int64_t push(std::int64_t input) const = 0;
        };

        struct Append : Button {
            std::int64_t value;

            explicit Append(const int value) : value(value) {}

            std::int64_t push(const std::int64_t input) const override {
                if (input == 0) {
                    return value;
                }

                return input * 10 + value;
            }
        };

        struct Multiply : Button {
            std::int64_t value;

            explicit Multiply(const int value) : value(value) {}

            std::int64_t push(const std::int64_t input) const override { return input * value; }
        };

        struct Divide : Button {
            std::int64_t value;

            explicit Divide(const int value) : value(value == 0 ? 1 : value) {}

            std::int64_t push(const std::int64_t input) const override {
                return static_cast<std::int64_t>(std::floor(input / value));
            }
        };

        struct Replace : Button {
            char from;
            char to;

            explicit Replace(const int from, const int to)
                : from(static_cast<char>('0' + from)), to(static_cast<char>('0' + to)) {}

            std::int64_t push(const std::int64_t input) const override {
                auto s = std::to_string(input);
                std::ranges::replace(s, from, to);
                auto a = std::stoll(s);

                return a;
            }
        };

        struct Oct : Button {
            explicit Oct() = default;

            std::int64_t push(const std::int64_t input) const override {
                return std::stoll(std::format("{:o}", input));
            }
        };

        struct Backspace : Button {
            explicit Backspace() = default;

            std::int64_t push(const std::int64_t input) const override {
                return static_cast<std::int64_t>(std::floor(input / 10));
            }
        };

        using Input = std::vector<std::unique_ptr<Button>>;

    namespace {
        using namespace lexy::dsl;

        // struct Buttons {
        //     static constexpr auto rule = list(integer<int>, sep(comma)) + eof;
        //     static constexpr auto value = lexy::as_list<Input>;
        // };
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day05.txt";
        static constexpr auto example_path = "examples/day05.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string>) {
            //             if (lines.size() != 1) {
            //                 return std::unexpected("Expected exactly one line of buttons");
            //             }
            //             const auto &text = lines.front();

            //             const lexy::string_input input(text.data(), text.size());
            //             auto result = lexy::parse<Numbers>(input, lexy::noop);
            //             if (!result) {
            //                 return std::unexpected(
            //                     "Expected comma-separated nonnegative integers in the int
            //                     range");
            //             }

            //             return std::move(result).value();

            Input input;
            input.emplace_back(std::make_unique<Append>(0));
            return std::move(input);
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

    TEST_CASE("day05 part1 example", "[day05]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        validate(Solution::part1).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day05 part1", "[day05][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part1).with_optional(Solution::input_path).equals(0);
    }

    TEST_CASE("day05 part2 example", "[day05]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        validate(Solution::part2).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day05 part2", "[day05][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part2).with_optional(Solution::input_path).equals(0);
    }

    TEST_CASE("day05 Append button", "Append works") {
        const auto button = Append{5};

        CHECK(button.push(0) == 5);
        CHECK(button.push(5) == 55);
        CHECK(button.push(55) == 555);
        CHECK(button.push(555) == 5555);
    }

    TEST_CASE("day05 Multiply button", "Multiply works") {
        const auto button = Multiply{5};

        CHECK(button.push(0) == 0);
        CHECK(button.push(1) == 5);
        CHECK(button.push(5) == 25);
        CHECK(button.push(25) == 125);
    }

    TEST_CASE("day05 Divide button", "Divide works") {
        const auto button = Divide{5};

        CHECK(button.push(0) == 0);
        CHECK(button.push(1) == 0);
        CHECK(button.push(5) == 1);
        CHECK(button.push(25) == 5);
        CHECK(button.push(5000000) == 1000000);

        // divide by 0 defaults to divide by 1
        auto death_button = Divide{0};
        CHECK(death_button.push(100) == 100);
    }

    TEST_CASE("day05 Replace button", "Replace works") {
        const auto button = Replace(1, 5);

        CHECK(button.push(1) == 5);
        CHECK(button.push(10) == 50);
        CHECK(button.push(101) == 505);
        CHECK(button.push(1101) == 5505);
        CHECK(button.push(1111) == 5555);
    }

    TEST_CASE("day05 Oct button", "Oct works") {
        const auto button = Oct();

        CHECK(button.push(42) == 52);
        CHECK(button.push(123) == 173);
        CHECK(button.push(173) == 255);
    }

    TEST_CASE("day05 Backspace button", "Backspace works") {
        const auto button = Backspace();

        CHECK(button.push(0) == 0);
        CHECK(button.push(1) == 0);
        CHECK(button.push(8) == 0);
        CHECK(button.push(42) == 4);
        CHECK(button.push(123) == 12);
        CHECK(button.push(173) == 17);
        CHECK(button.push(10001) == 1000);
    }
#endif
} // namespace aoc::day05
