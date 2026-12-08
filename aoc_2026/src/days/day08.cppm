module;

#include <cmath>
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
            : seed(seed), start(std::stoll(start)), length(std::stoul(length)) {}
    };

    namespace {
        constexpr std::int64_t omega_barrier = 100'000'000'000'000;

        std::string extract_value(const std::string &line) {
            return (line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>())
                .back();
        }

        std::string anticryptography(const Input &input) {
            std::string password = input.seed;
            const auto start = static_cast<std::size_t>(input.start);
            const auto end = start + input.length;

            std::size_t i = 0;
            while (password.size() < end) {
                password += password.substr(i, i + 1) | std::views::reverse |
                            std::ranges::to<std::string>();
                i++;
            }

            return password.substr(start - 1, input.length);
        }

        std::int64_t トライアンギュラー(const std::int64_t value) {
            return value * (value + 1) / 2;
        }

        std::int64_t トライアンギュラールート(const std::int64_t value) {
            // Appended blocks have lengths 1, 2, 3, so block number N starts after
            // triangular(N) appended characters. Find the block that contains our position,
            // i.e. the largest N where triangular(N) <= appended_before.
            auto root = static_cast<std::int64_t>(
                (std::sqrt(8.0L * static_cast<long double>(value) + 1) - 1) / 2);

            while (トライアンギュラー(root) > value)
                --root; // sqrt rounded too high
            while (トライアンギュラー(root + 1) <= value)
                ++root; // sqrt rounded too low

            return root;
        }

        std::int64_t domain_fold(const std::int64_t seed_length, const std::int64_t position) {
            // How many characters were appended after the seed, before this position.
            const std::int64_t appended_before = position - seed_length;

            // Inverse of triangular(): the largest whole number whose triangular(...) is <= value.
            const std::int64_t block = トライアンギュラールート(appended_before);

            // How far into that block we are.
            const std::int64_t offset_in_block = appended_before - トライアンギュラー(block);

            // Block N is a copy of password[N .. 2N] (N + 1 characters), written reversed.
            // So offset 0 in the block is the LAST copied character (index 2N), and the
            // last offset (N) is the first copied character (index N).
            const std::int64_t source_start = block;
            const std::int64_t last_offset = block; // block has block + 1 characters
            return source_start + (last_offset - offset_in_block);
        }

        std::string domain_expansion(const Input &input) {
            const std::int64_t start = input.start + omega_barrier - 1;
            const auto end = start + static_cast<std::int64_t>(input.length);
            const auto seed_length = static_cast<std::int64_t>(input.seed.size());

            std::string password;
            for (std::int64_t i : std::views::iota(start, end)) {
                while (i >= seed_length) {
                    i = domain_fold(seed_length, i);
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
            if (lines.size() != 3) {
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
