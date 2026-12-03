module;

#include <algorithm>
#include <expected>
#include <map>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>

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
        enum class WAYPOINT : std::int64_t {
            R = 1,
            O = 2,
            Y = 3,
            G = 4,
            B = 5,
            V = 6,
        };

        using Input = std::vector<WAYPOINT>;
        using Grouped = std::map<WAYPOINT, std::int64_t>;

        struct Tracking {
            WAYPOINT waypoint;
            std::int64_t distance;

            explicit Tracking(const WAYPOINT waypoint, const std::int64_t distance)
                : waypoint{waypoint}, distance{distance} {}

            void advance(const WAYPOINT target, const std::int64_t dist) {
                this->waypoint = target;
                this->distance += dist;
            }
        };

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

            static constexpr auto rule = dsl::terminator(dsl::eol).list(dsl::symbol<waypoint_sym>);

            static constexpr auto value = lexy::as_list<Input>;
        };

        int calculate_distance(const WAYPOINT &a, const WAYPOINT &b) {
            const auto from = std::to_underlying(a);
            const auto to = std::to_underlying(b);
            constexpr auto cycle_length = std::to_underlying(WAYPOINT::V);

            return static_cast<int>(from < to ? to - from : cycle_length - from + to);
        }

        Tracking travel(Tracking acc, const WAYPOINT &target) {
            acc.advance(target, calculate_distance(acc.waypoint, target));

            return acc;
        }

        std::int64_t calculate_longest_distance(Grouped remaining) {
            Tracking current(WAYPOINT::R, 0);

            do {
                Tracking next{current.waypoint, 0};
                for (const auto key : remaining | std::views::keys) {
                    if (const auto dist = calculate_distance(current.waypoint, key); dist > next.distance) {
                        next = Tracking(key, dist);
                    }
                }

                current.advance(
                    next.waypoint,
                    next.distance + (--remaining[next.waypoint]) * 6
                );

                remaining.erase(next.waypoint);
            } while (!remaining.empty());

            return current.distance;
        }
    } // namespace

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
                return std::unexpected("Expected string containing only roygbv");
            }

            return std::move(result).value();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            const auto [_, total] = input | reduce(Tracking(WAYPOINT::R, 0), travel);

            return total;
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) {
            return calculate_longest_distance(
                input | reduce(Grouped{}, [](Grouped counts, const WAYPOINT &waypoint) {
                    ++counts[waypoint];
                    return counts;
                }));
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
        validate(Solution::part2).with(Solution::example_path).equals(25);
    }

    TEST_CASE("day02 part2", "[day02][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(5845);
    }
#endif
} // namespace aoc::day02
