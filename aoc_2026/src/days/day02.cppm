module;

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
        using Tracking = std::pair<WAYPOINT, std::int64_t>;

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
            acc.second += calculate_distance(acc.first, target);
            acc.first = target;

            return acc;
        }

        std::int64_t calculate_longest_distance(Grouped remaining) {
            auto total = 0;
            auto current = WAYPOINT::R;

            while (!remaining.empty()) {
                auto max = 0;
                auto next = current;
                for (const auto key : remaining | std::views::keys) {
                    if (const int dist = calculate_distance(current, key); dist > max) {
                        max = dist;
                        next = key;
                    }
                }

                remaining[next]--;
                if (remaining[next] <= 0) {
                    remaining.erase(next);
                }

                total += max;
                current = next;
            }

            return total;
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
            const auto [_, total] = input | reduce(std::make_pair(WAYPOINT::R, 0), travel);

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
