module;

#include <expected>
#include <map>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <variant>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day07;

import aoc.utils.coordinate;
import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day07 {
    struct Absolute {
        Coordinate coordinate;

        explicit Absolute(const Coordinate &coordinate) : coordinate(coordinate) {}

        Coordinate execute() const { return coordinate; }
    };

    struct Instruction;

    struct Relative {
        Coordinate offset;
        const Instruction *from;

        explicit Relative(const Coordinate &offset, const Instruction *from)
            : offset(offset), from(from) {}

        Coordinate execute() const;
    };

    struct Between {
        const Instruction *a;
        const Instruction *b;

        explicit Between(const Instruction *a, const Instruction *b) : a(a), b(b) {}

        Coordinate execute() const; // declaration only
    };

    using Resolver = std::variant<Absolute, Relative, Between>;

    struct Instruction {
        mutable std::optional<Coordinate> resolved_coordinate;
        Resolver resolver;

        explicit Instruction(const Resolver &resolver)
            : resolved_coordinate(std::nullopt), resolver(resolver) {}

        Coordinate execute() const;
    };

    Coordinate Relative::execute() const { return this->from->execute() + this->offset; }

    // Instruction is now complete, so its members can be used
    inline Coordinate Between::execute() const {
        const Coordinate first = a->execute();
        const Coordinate second = b->execute();

        return first | second;
    }

    inline Coordinate Instruction::execute() const {
        if (!resolved_coordinate) {
            resolved_coordinate = std::visit([](const auto &r) { return r.execute(); }, resolver);
        }
        return *resolved_coordinate;
    }

    namespace {
        namespace dsl = lexy::dsl;

        struct RelativeSpec {
            Coordinate offset;
            std::string from;
        };

        struct BetweenSpec {
            std::string a, b;
        };

        struct ParsedInstruction {
            std::string name;
            std::variant<Absolute, RelativeSpec, BetweenSpec> resolver;
        };

        struct Name {
            static constexpr auto rule = dsl::identifier(dsl::ascii::alpha);
            static constexpr auto value = lexy::as_string<std::string>;
        };

        struct Number {
            static constexpr auto rule = dsl::sign + dsl::integer<int>;
            static constexpr auto value = lexy::as_integer<int>;
        };

        struct Point {
            static constexpr auto rule = dsl::p<Number> + dsl::comma + dsl::p<Number>;
            static constexpr auto value = lexy::construct<Coordinate>;
        };

        struct InstructionLine {
            static constexpr auto whitespace = dsl::ascii::blank;

            static constexpr auto absolute = LEXY_LIT("at") >> dsl::p<Point>;
            static constexpr auto between = LEXY_LIT("between") >>
                                            dsl::p<Name> + LEXY_LIT("and") + dsl::p<Name>;
            static constexpr auto relative = dsl::else_ >>
                                             dsl::p<Point> + LEXY_LIT("from") + dsl::p<Name>;

            static constexpr auto rule =
                dsl::p<Name> + LEXY_LIT("is") + (absolute | between | relative) + dsl::eof;

            static constexpr auto value = lexy::callback<ParsedInstruction>(
                [](std::string name, const Coordinate point) {
                    return ParsedInstruction{.name = std::move(name), .resolver = Absolute{point}};
                },
                [](std::string name, std::string a, std::string b) {
                    return ParsedInstruction{.name = std::move(name),
                                             .resolver =
                                                 BetweenSpec{.a = std::move(a), .b = std::move(b)}};
                },
                [](std::string name, const Coordinate offset, std::string from) {
                    return ParsedInstruction{
                        .name = std::move(name),
                        .resolver = RelativeSpec{.offset = offset, .from = std::move(from)}};
                });
        };

        using LinkedInstructions = std::map<std::string, Instruction>;
        using Input = std::map<std::string, ParsedInstruction>;

        Instruction *link(const std::string &name, const Input &parsed,
                          LinkedInstructions &linked) {
            if (const auto it = linked.find(name); it != linked.end()) {
                return &it->second;
            }

            const auto &spec = parsed.at(name).resolver;
            auto resolver = std::visit(
                [&]<typename T0>(const T0 &entry) -> Resolver {
                    using T = std::remove_cvref_t<T0>;

                    if constexpr (std::is_same_v<T, Absolute>) {
                        return entry;
                    } else if constexpr (std::is_same_v<T, RelativeSpec>) {
                        return Relative(entry.offset, link(entry.from, parsed, linked));
                    } else {
                        return Between(link(entry.a, parsed, linked),
                                       link(entry.b, parsed, linked));
                    }
                },
                spec);

            const auto it = linked.emplace(name, Instruction(std::move(resolver))).first;
            return &it->second;
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day07.txt";
        static constexpr auto example_path = "examples/day07.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            Input instructions;

            for (const auto &line : lines) {
                const lexy::string_input source(line.data(), line.size());
                auto result = lexy::parse<InstructionLine>(source, lexy::noop);
                if (!result) {
                    return std::unexpected("Invalid instruction: " + line);
                }

                auto instruction = std::move(result).value();
                instructions.emplace(instruction.name, std::move(instruction));
            }

            return instructions;
        }

        [[nodiscard]] static Coordinate part1(const Input &input) {
            LinkedInstructions linked;
            return link("SHOVEL", input, linked)->execute();
        }

        [[nodiscard]] static std::int64_t part2(const Input &) {
            // Part 2 does not exist
            return 0;
        }
    };

#ifdef AOC_TESTING
    namespace {
        const auto validate = aoc::test::Validator(Solution::parse);
    }

    TEST_CASE("day07 part1 example", "[day07]") {
        validate(Solution::part1).with(Solution::example_path).equals(Coordinate(10185, 13797));
    }

    TEST_CASE("day07 part1", "[day07][input]") {
        validate(Solution::part1)
            .with_optional(Solution::input_path)
            .equals(Coordinate(18916, 12073));
    }
#endif
} // namespace aoc::day07
