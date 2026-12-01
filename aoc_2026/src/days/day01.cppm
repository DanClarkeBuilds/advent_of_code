module;

#include <algorithm>
#include <expected>
#include <map>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#include <__ranges/transform_view.h>
#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day01;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day01 {
    using Input = std::vector<std::int64_t>;
    using FlipMap = std::multimap<std::int64_t, std::int64_t>;
    using FlipPair = std::pair<std::int64_t, std::int64_t>;

    static FlipMap accumulate(FlipMap acc, const std::int64_t &id) {
        if (const auto search = acc.find(id); search != acc.end()) {
            ++search->second;
        } else {
            acc.insert({id, 1});
        }

        return acc;
    };

    static FlipPair flip(const FlipPair &record) { return std::pair{record.second, record.first}; }

    static std::int64_t get_rank(const FlipPair &record) { return record.second; }

    template <class Comp = std::ranges::greater>
    static std::int64_t locate(const Input &input, const Comp comp, const int take) {
        auto count = std::ranges::fold_left(input, FlipMap{}, accumulate) |
                     std::views::transform(flip) | std::ranges::to<std::vector<FlipPair>>();

        std::ranges::sort(count, comp, &FlipPair::first);

        const auto top3 = count | std::views::take(take) | std::views::transform(get_rank) |
                          std::ranges::to<std::vector<std::int64_t>>();

        return std::ranges::fold_left(top3, 1, std::multiplies{});
    }

    export struct Solution {
        static constexpr auto input_path = "inputs/day01.txt";
        static constexpr auto example_path = "examples/day01.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            return lines | std::views::transform([](auto &id) { return std::stoll(id); }) |
                   std::ranges::to<Input>();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            return locate(input, std::ranges::greater{}, 3);
        }

        [[nodiscard]] static std::int64_t part2(const Input &input) {
            return locate(input, std::ranges::less{}, 3);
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
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part2).with_optional(Solution::input_path).equals(134809948);
    }
#endif
} // namespace aoc::day01
