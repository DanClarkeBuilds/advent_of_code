module;

#include <expected>
#include <memory>
#include <ranges>
#include <set>
#include <span>
#include <string>
#include <vector>

#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

#include "catch2/internal/catch_preprocessor.hpp"

#ifdef AOC_TESTING
#include <catch2/catch_test_macros.hpp>
#endif

export module aoc.day06;

import aoc.pipes;

#ifdef AOC_TESTING
import aoc.test;
#endif

namespace aoc::day06 {
    struct NodeConfig {
        int id;
        std::vector<int> links;

        explicit NodeConfig(const int id, const std::vector<int> &links) : id(id), links(links) {}
    };

    struct Node : public std::enable_shared_from_this<Node>{
        int id;
        std::set<std::shared_ptr<Node>> nodes;

        explicit Node(const int id) : id(id), nodes({}) {}

        void link_node(const std::shared_ptr<Node> &link) {
            this->nodes.insert(link);
            link->nodes.insert(shared_from_this());
        }
    };

    using Input = std::vector<NodeConfig>;
    using Network = std::set<std::shared_ptr<Node>>;
    using Grid = std::vector<std::vector<std::shared_ptr<Node>>>;

    namespace {
        namespace dsl = lexy::dsl;

        struct LinksParser {
            static constexpr auto rule = dsl::list(dsl::integer<int>, dsl::sep(dsl::comma));
            static constexpr auto value = lexy::as_list<std::vector<int>>;
        };

        struct NodeConfigParser {
            static constexpr auto rule =
                dsl::integer<int> + dsl::hyphen + dsl::p<LinksParser> + dsl::eof;
            static constexpr auto value = lexy::construct<NodeConfig>;
        };

        std::expected<NodeConfig, std::string> parse_node_config(const std::string_view line) {
            const lexy::string_input input(line.data(), line.size());

            auto result = lexy::parse<NodeConfigParser>(input, lexy::noop);
            if (!result) {
                return std::unexpected("Expected a node");
            }

            return std::move(result).value();
        }

        Network connect_nodes(const Input &input) {
            std::set<std::shared_ptr<Node>> nodes;

            auto find = [&nodes](auto &id) {
                return std::ranges::find_if(nodes, [&id](auto& n) {
                    return n->id == id;
                });
            };

            for (auto config : input) {
                auto current_node = std::make_shared<Node>(config.id);
                if (auto found_node = find(current_node->id); found_node != nodes.end()) {
                    current_node = *found_node;
                } else {
                    nodes.insert(current_node);
                }

                for (const auto link : config.links) {
                    if (auto link_node = find(link); link_node != nodes.end()) {
                        current_node->link_node(*link_node);
                    } else {
                        auto new_node = std::make_shared<Node>(link);
                        current_node->link_node(new_node);
                        nodes.insert(new_node);
                    }
                }
            }

            return nodes;
        }

        Grid nodes_to_grid(std::set<std::shared_ptr<Node>>) {
            Grid grid{};

            return grid;
        }
    } // namespace

    export struct Solution {
        static constexpr auto input_path = "inputs/day06.txt";
        static constexpr auto example_path = "examples/day06.txt";

        [[nodiscard]] static std::expected<Input, std::string>
        parse(const std::span<const std::string> lines) {
            return lines | std::views::transform(parse_node_config) | collect_expected<Input>();
        }

        [[nodiscard]] static std::int64_t part1(const Input &input) {
            const auto nodes = connect_nodes(input);
            const auto grid = nodes_to_grid(nodes);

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

    TEST_CASE("day06 part1 example", "[day06]") {
        validate(Solution::part1).with(Solution::example_path).equals(6);
    }

    TEST_CASE("day06 part1", "[day06][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part1).with_optional(Solution::input_path).equals(0);
    }

    TEST_CASE("day06 part2 example", "[day06]") {
        SKIP("TODO: add the example and expected answer, then remove this SKIP.");
        validate(Solution::part2).with(Solution::example_path).equals(0);
    }

    TEST_CASE("day06 part2", "[day06][input]") {
        SKIP("TODO: set the expected answer, then remove this SKIP.");
        validate(Solution::part2).with_optional(Solution::input_path).equals(0);
    }
#endif
} // namespace aoc::day06
