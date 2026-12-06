module;

#include <algorithm>
#include <cmath>
#include <expected>
#include <functional>
#include <iostream>
#include <set>
#include <span>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day05;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day05 {

    struct Append {
        std::int64_t value;

        explicit Append(const int value) : value(value) {}

        std::int64_t push(const std::int64_t input) const {
            if (input == 0) {
                return value;
            }

            return input * 10 + value;
        }
    };

    struct Multiply {
        std::int64_t value;

        explicit Multiply(const int value) : value(value) {}

        std::int64_t push(const std::int64_t input) const { return input * value; }
    };

    struct Divide {
        std::int64_t value;

        explicit Divide(const int value) : value(value == 0 ? 1 : value) {}

        std::int64_t push(const std::int64_t input) const {
            return static_cast<std::int64_t>(std::floor(input / value));
        }
    };

    struct Replace {
        char from;
        char to;

        explicit Replace(const int from, const int to)
            : from(static_cast<char>('0' + from)), to(static_cast<char>('0' + to)) {}

        std::int64_t push(const std::int64_t input) const {
            auto s = std::to_string(input);
            std::ranges::replace(s, from, to);
            return std::stoll(s);
        }
    };

    struct Oct {
        explicit Oct() = default;

        static std::int64_t push(const std::int64_t input) {
            return std::stoll(std::format("{:o}", input));
        }
    };

    struct Backspace {
        explicit Backspace() = default;

        static std::int64_t push(const std::int64_t input) {
            return static_cast<std::int64_t>(std::floor(input / 10));
        }
    };

    using ButtonValue = std::variant<Append, Multiply, Divide, Replace, Oct, Backspace>;
    using Input = std::vector<ButtonValue>;

    namespace {
        namespace dsl = lexy::dsl;

        template <class B, auto Lit = LEXY_LIT("")> struct IntParser {
            static constexpr auto rule = Lit >> dsl::integer<int>;
            static constexpr auto value = lexy::construct<B>;
        };

        template <class B, auto Lit> struct FunctionParser {
            static constexpr auto rule = Lit;
            static constexpr auto value = lexy::construct<B>;
        };

        struct ReplaceParser {
            static constexpr auto arrow = LEXY_LIT("->");
            static constexpr auto rule = dsl::lookahead(arrow, dsl::lit_c<']'>) >>
                                         dsl::integer<int> + arrow + dsl::integer<int>;
            static constexpr auto value = lexy::construct<Replace>;
        };

        struct Button {
            static constexpr auto rule = dsl::square_bracketed(
                dsl::p<ReplaceParser> | dsl::p<IntParser<Multiply, LEXY_LIT("*")>> |
                dsl::p<IntParser<Divide, LEXY_LIT("/")>> |
                dsl::p<FunctionParser<Oct, LEXY_LIT("oct")>> |
                dsl::p<FunctionParser<Backspace, LEXY_LIT("bksp")>> | dsl::p<IntParser<Append>>);
            static constexpr auto value = lexy::construct<ButtonValue>;
        };

        struct Buttons {
            static constexpr auto whitespace = dsl::ascii::blank;
            static constexpr auto rule = dsl::list(dsl::p<Button>) + dsl::eof;
            static constexpr auto value = lexy::as_list<Input>;
        };

        std::int64_t push(const ButtonValue &b, std::int64_t input) {
            return std::visit([&](const auto &button) { return button.push(input); }, b);
        }

        void explore(const Input &input, const std::size_t left, const std::int64_t value,
                     const std::function<void(std::int64_t)> &done) {
            if (left == 0) {
                done(value);
                return;
            }
            for (const auto &b : input) {
                explore(input, left - 1, push(b, value), done);
            }
        }

        std::int64_t expand(const Input &input) {
            auto seen = std::set{0ll};
            auto pending = std::vector{0ll};
            auto total = 0ll;

            for (std::size_t i = 0; i < pending.size(); ++i) {
                const auto value = pending[i];

                for (const auto &button : input) {
                    const auto next = push(button, value);
                    if (next > 9999) {
                        continue;
                    }

                    if (seen.insert(next).second) {
                        pending.push_back(next);
                        total += next;
                    }
                }
            }

            return total;
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day05.txt";
        static constexpr auto example_path = "examples/day05.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            if (lines.size() != 1) {
                return std::unexpected("Expected exactly one line of characters");
            }
            const auto &text = lines.front();

            const lexy::string_input input(text.data(), text.size());
            auto result = lexy::parse<Buttons>(input, lexy::noop);
            if (!result) {
                return std::unexpected("Expected string containing only [buttons]");
            }

            return std::move(result).value();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            std::set<std::int64_t> numbers;

            explore(input, 3, 0ll, [&numbers](auto value) { numbers.insert(value); });

            return numbers | reduce(0, std::plus{});
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) { return expand(input); }
    };

#ifdef AOC_TESTING
    namespace {
        const auto validate = aoc::test::Validator(Solution::parse);
    }

    TEST_CASE("day05 part1 example", "[day05]") {
        validate(Solution::part1).with(Solution::example_path).equals(4268);
    }

    TEST_CASE("day05 part1", "[day05][input]") {
        validate(Solution::part1).with_optional(Solution::input_path).equals(23972);
    }

    TEST_CASE("day05 part2 example", "[day05]") {
        validate(Solution::part2).with(Solution::example_path).equals(35332647);
    }

    TEST_CASE("day05 part2", "[day05][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(41361389);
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
        CHECK(Oct::push(42) == 52);
        CHECK(Oct::push(123) == 173);
        CHECK(Oct::push(173) == 255);
    }

    TEST_CASE("day05 Backspace button", "Backspace works") {
        CHECK(Backspace::push(0) == 0);
        CHECK(Backspace::push(1) == 0);
        CHECK(Backspace::push(8) == 0);
        CHECK(Backspace::push(42) == 4);
        CHECK(Backspace::push(123) == 12);
        CHECK(Backspace::push(173) == 17);
        CHECK(Backspace::push(10001) == 1000);
    }
#endif
} // namespace aoc::day05
