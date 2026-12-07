module;

#include <algorithm>
#include <cmath>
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

    struct Node : std::enable_shared_from_this<Node> {
        int id;
        std::set<std::shared_ptr<Node>> nodes;
        bool claimed;

        explicit Node(const int id) : id(id), nodes({}), claimed(false) {}

        void claim() { this->claimed = true; }

        void link_node(const std::shared_ptr<Node> &link) {
            this->nodes.insert(link);
            link->nodes.insert(shared_from_this());
        }
    };

    struct PositionedNode {
        std::shared_ptr<Node> node;

        std::size_t x;
        std::size_t y;

        std::size_t expected_x;
        std::size_t expected_y;

        std::size_t width;
        std::size_t height;

        explicit PositionedNode(const std::shared_ptr<Node> &node, const std::size_t x,
                                const std::size_t y, const std::size_t expected_x,
                                const std::size_t expected_y, const std::size_t width,
                                const std::size_t height)
            : node(node), x(x), y(y), expected_x(expected_x), expected_y(expected_y), width(width),
              height(height) {}

        bool at_expected_position(const std::size_t offset_x, const std::size_t offset_y) const {
            return this->x + offset_x == expected_x && this->y + offset_y == this->expected_y;
        }

        std::pair<std::size_t, std::size_t> get_offset() const {
            return {
                this->expected_x - this->x,
                this->expected_y - this->y
            };
        }
    };

    using Input = std::vector<NodeConfig>;
    using Nodes = std::set<std::shared_ptr<Node>>;
    using Row = std::vector<std::shared_ptr<Node>>;
    using Grid = std::vector<Row>;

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

        Nodes connect_nodes(const Input &input) {
            std::set<std::shared_ptr<Node>> nodes;

            auto find = [&nodes](auto &id) {
                return std::ranges::find_if(nodes, [&id](auto &n) { return n->id == id; });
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

        Row find_first_row(const Nodes &nodes) {
            const auto start =
                std::ranges::find_if(nodes, [](const auto &n) { return n->nodes.size() == 2; });

            if (start == nodes.end()) {
                return {};
            }

            auto node = (*start);
            std::shared_ptr<Node> previous;

            Row row{node};
            do {
                for (const auto &link : node->nodes) {
                    if (link != previous && link->nodes.size() < 4) { // is top row
                        row.push_back(link);
                        previous = node;
                        node = link;
                        break;
                    }
                }
            } while (node->nodes.size() != 2);

            return row;
        }

        Row find_row_below(const Row &nodes) {
            Row row;

            for (const auto &above : nodes) {
                const auto below =
                    std::ranges::find_if(above->nodes, [](const auto &n) { return !n->claimed; });
                if (below == above->nodes.end()) {
                    break;
                }
                row.push_back(*below);
            }

            return row;
        }

        Grid nodes_to_grid(const Nodes &nodes) {
            Grid grid{};

            auto row = find_first_row(nodes);

            while (!row.empty()) {
                for (const auto &node : row) {
                    node->claim();
                }

                grid.push_back(std::move(row));
                row = find_row_below(grid.back());
            }

            return grid;
        }

        std::int64_t find_center(const Grid &grid) {
            const auto width = static_cast<std::size_t>(std::floor(grid.size() / 2));
            const auto height = static_cast<std::size_t>(std::floor(grid.front().size() / 2));

            return grid[height][width]->id;
        }

        PositionedNode find_node(const Grid &grid, const int id, const std::size_t expected_x = 0,
                                 const std::size_t expected_y = 0) {
            const std::size_t height = grid.size();
            const std::size_t width = grid.front().size();

            for (std::size_t y = 0; y < height; ++y) {
                for (std::size_t x = 0; x < width; ++x) {
                    if (grid[y][x]->id == id) {
                        return PositionedNode(grid[y][x], x, y, expected_x, expected_y, width,
                                              height);
                    }
                }
            }

            return PositionedNode(nullptr, 0, 0, expected_x, expected_y, width, height);
        }

        bool is_correct_orientation (const Grid &grid) {
            const auto node_1 = find_node(grid, 1, 47, 30);
            const auto [dx, dy] = node_1.get_offset();

            const auto node_2 = find_node(grid, 2, 29,59);
            const auto node_3 = find_node(grid, 3,56,35);

            return node_2.at_expected_position(dx, dy) && node_3.at_expected_position(dx, dy);
        }

        Grid flip_grid (const Grid &grid) {
            return grid | std::views::reverse | std::ranges::to<Grid>();
        }

        Grid rotate_grid (const Grid &grid) {
            if (grid.empty()) {
                return {};
            }

            const auto height = grid.size();
            const auto width = grid.front().size();
            Grid rotated(width, Row(height));

            for (std::size_t row = 0; row < height; ++row) {
                for (std::size_t col = 0; col < width; ++col) {
                    rotated[col][height - 1 - row] = grid[row][col];
                }
            }

            return rotated;
        }

        std::pair<std::size_t, std::size_t> find_2026 (const Grid &grid) {
            const auto node_1 = find_node(grid, 1, 47, 30);
            const auto [dx, dy] = node_1.get_offset();

            const auto node_2026 = find_node(grid, 2026);
            auto x = node_2026.x + dx;
            auto y = node_2026.y + dy;

            return std::make_pair(x, y);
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
            return find_center(nodes_to_grid(connect_nodes(input)));
        }

        [[nodiscard]] static std::pair<std::size_t, std::size_t> part2(const Input &input) {
            const auto original = nodes_to_grid(connect_nodes(input));

            for (const bool flipped : {false, true}) {
                auto candidate = flipped ? flip_grid(original) : original;

                for (int turn = 0; turn < 4; ++turn) {
                    if (is_correct_orientation(candidate)) {
                        return find_2026(candidate);
                    }
                    candidate = rotate_grid(candidate);
                }
            }

            return {0, 0};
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
        validate(Solution::part1).with_optional(Solution::input_path).equals(680);
    }

    TEST_CASE("day06 part2", "[day06][input]") {
        validate(Solution::part2).with_optional(Solution::input_path).equals(std::pair(31, 49));
    }
#endif
} // namespace aoc::day06
