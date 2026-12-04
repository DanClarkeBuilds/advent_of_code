module;

#include <algorithm>
#include <expected>
#include <functional>
#include <map>
#include <ranges>
#include <string>
#include <vector>

export module aoc.pipes;

export namespace aoc {
    template <class Input>
    struct collect_expected : std::ranges::range_adaptor_closure<collect_expected<Input>> {
        explicit constexpr collect_expected() {}

        template <std::ranges::input_range R>
        constexpr std::expected<Input, std::string> operator()(R &&r) const {
            Input input;

            for (auto record : r) {
                if (!record) {
                    return std::unexpected(record.error());
                }

                input.push_back(std::move(*record));
            }

            return input;
        }
    };

    template <class Init, class Proj>
    struct reduce : std::ranges::range_adaptor_closure<reduce<Init, Proj>> {
        Init init;
        Proj projection;

        explicit constexpr reduce(Init init, Proj projection)
            : init(init), projection(projection) {}

        template <std::ranges::input_range R> constexpr auto operator()(R &&r) const {
            return std::ranges::fold_left(std::forward<R>(r), init, projection);
        }
    };

    template <class Comp = std::ranges::less, class Proj = std::identity>
    struct sorted : std::ranges::range_adaptor_closure<sorted<Comp, Proj>> {
        Comp comparator;
        Proj projection;

        explicit constexpr sorted(Comp comp = {}, Proj proj = {})
            : comparator(comp), projection(proj) {}

        template <std::ranges::input_range R> constexpr auto operator()(R &&r) const {
            auto v = std::forward<R>(r) | std::ranges::to<std::vector>();
            std::ranges::sort(v, comparator, projection);
            return v;
        }
    };

    template <class Proj = std::identity>
    struct product : std::ranges::range_adaptor_closure<product<Proj>> {
        Proj projection;

        explicit constexpr product(Proj proj = {}) : projection(proj) {}

        template <std::ranges::input_range R> constexpr auto operator()(R &&r) const {
            return std::forward<R>(r) | std::views::transform(projection) |
                   reduce(std::int64_t{1}, std::multiplies<std::int64_t>{});
        }
    };
} // namespace aoc