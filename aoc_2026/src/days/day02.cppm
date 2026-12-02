module;

#include <expected>
#include <span>
#include <string>
#include <ranges>
#include <vector>
#include <iostream>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day02;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day02 {
    namespace {
        enum class WAYPOINT: std::int64_t {
            R = 1,
            O = 2,
            Y = 3,
            G = 4,
            B = 5,
            V = 6,
        };

        using Input = std::vector<WAYPOINT>;
        using Tracking = std::pair<WAYPOINT, std::int64_t>;

        constexpr WAYPOINT operator-(const WAYPOINT a, const WAYPOINT b) {
            return static_cast<WAYPOINT>(static_cast<int>(a) - static_cast<int>(b));
        }
        constexpr WAYPOINT operator+(const WAYPOINT a, const WAYPOINT b) {
            return static_cast<WAYPOINT>(static_cast<int>(a) + static_cast<int>(b));
        }

        namespace dsl = lexy::dsl;

        struct Waypoints {
            static constexpr auto waypoint_sym =
                lexy::symbol_table<WAYPOINT>
                    .map<'r'>(WAYPOINT::R)
                    .map<'o'>(WAYPOINT::O)
                    .map<'y'>(WAYPOINT::Y)
                    .map<'g'>(WAYPOINT::G)
                    .map<'b'>(WAYPOINT::B)
                    .map<'v'>(WAYPOINT::V);

            static constexpr auto rule =
                dsl::terminator(dsl::eol).list(dsl::symbol<waypoint_sym>);

            static constexpr auto value = lexy::as_list<Input>;
        };

        Tracking distance(Tracking acc, const WAYPOINT &t) {
            acc.second += static_cast<int>(
                acc.first < t
                    ? t - acc.first
                    : WAYPOINT::V - acc.first + t
            );
            acc.first = t;

            return acc;
        }
    }

    export struct Solution {
        static constexpr auto input_path = "inputs/day02.txt";
        static constexpr auto example_path = "examples/day02.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            if (lines.size() != 1) {
                return std::unexpected("Expected exactly one line of characters");
            }
            const auto &text = lines.front();

            const lexy::string_input input(text.data(), text.size());
            auto result = lexy::parse<Waypoints>(input, lexy::noop);
            if (!result) {
                return std::unexpected(
                    "Expected string containing only roygbv");
            }

            return std::move(result).value();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            const auto [fst, snd] = input | reduce(std::make_pair(WAYPOINT::R, 0), distance);

            return snd;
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

    TEST_CASE("day02 part1 example", "[day02]") {
        validate(Solution::part1).with(Solution::example_path).equals(16);
    }

    TEST_CASE("day02 part1", "[day02][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part1).with_optional(Solution::input_path).equals(3568);
    }

    TEST_CASE("day02 part2 example", "[day02]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        validate(Solution::part2).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day02 part2", "[day02][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part2).with_optional(Solution::input_path).equals(0);
    }
#endif
} // namespace aoc::day02
