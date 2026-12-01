module;

#include <algorithm>
#include <expected>
#include <functional>
#include <map>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day01;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day01 {
    using Input = std::vector<std::int64_t>;
    using FlipMap = std::map<std::int64_t, std::int64_t>;
    using FlipPair = std::pair<std::int64_t, std::int64_t>;

    namespace {
        template <class Init, class Proj>
        struct reduce : std::ranges::range_adaptor_closure<reduce<Init, Proj>> {
            Init init;
            Proj projection;

            explicit constexpr reduce(Init init, Proj projection)
                : init(init), projection(projection) {}

            template <std::ranges::input_range R> auto operator()(R &&r) const {
                return std::ranges::fold_left(std::forward<R>(r), init, projection);
            }
        };

        template <class Proj = std::identity>
        struct product : std::ranges::range_adaptor_closure<product<Proj>> {
            Proj projection;

            explicit constexpr product(Proj proj = {}) : projection(proj) {}

            template <std::ranges::input_range R> auto operator()(R &&r) const {
                return std::forward<R>(r) | std::views::transform(projection) |
                       reduce(std::int64_t{1}, std::multiplies<std::int64_t>{});
            }
        };

        template <class Comp = std::ranges::less, class Proj = std::identity>
        struct sorted : std::ranges::range_adaptor_closure<sorted<Comp, Proj>> {
            Comp comparator;
            Proj projection;

            explicit constexpr sorted(Comp comp = {}, Proj proj = {})
                : comparator(comp), projection(proj) {}

            template <std::ranges::input_range R> auto operator()(R &&r) const {
                auto v = std::forward<R>(r) | std::ranges::to<std::vector>();
                std::ranges::sort(v, comparator, projection);
                return v;
            }
        };

        template <class Comp>
        std::int64_t locate(const Input &input, const Comp comp, const std::size_t take) {
            return input |
                   reduce(FlipMap{},
                          [](FlipMap acc, const std::int64_t id) {
                              ++acc[id];
                              return acc;
                          }) |
                   std::ranges::to<std::vector<FlipPair>>() | sorted(comp, &FlipPair::second) |
                   std::views::take(take) | product(&FlipPair::first);
        }
    } // namespace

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
        validate(Solution::part2).with_optional(Solution::input_path).equals(134809948);
    }
#endif
} // namespace aoc::day01
