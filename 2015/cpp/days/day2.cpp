#include "day2.hpp"

#include "util.hpp"

#include <algorithm>
#include <array>
#include <ranges>


Day2::Day2(std::string path) : path{std::move(path)}
{
}
std::variant<uint64_t, int64_t, std::string> Day2::Part1(const std::string& input)
{
    auto     xs = util::string_to_vec(input, "\n");
    uint64_t ans{};
    for (const auto& line : xs)
    {
        auto parse = line | std::ranges::views::split('x') |
                     std::views::transform(
                         [](auto&& r)
                         {
                             int val = 0;
                             std::from_chars(r.data(), r.data() + r.size(), val);
                             return val;
                         });
        auto it    = parse.begin();

        uint64_t l    = *it++;
        uint64_t w    = *it++;
        uint64_t h    = *it++;
        uint64_t area = l * w; // std::min(l * w, std::min(l * h, w * h));
        ans += 2 * l * w + 2 * w * h + 2 * h * l + area;
    }
    return ans;
}
std::variant<uint64_t, int64_t, std::string> Day2::Part2(const std::string& input)
{
    auto     xs = util::string_to_vec(input, "\n");
    uint64_t ans{};
    for (const auto& line : xs)
    {
        auto parse = line | std::ranges::views::split('x') |
                     std::views::transform(
                         [](auto&& r)
                         {
                             int val = 0;
                             std::from_chars(r.data(), r.data() + r.size(), val);
                             return val;
                         });
        auto it    = parse.begin();

        uint64_t l         = *it++;
        uint64_t w         = *it++;
        uint64_t h         = *it++;
        uint64_t perimeter = l + l + w + w + h + h - std::max({l + l, w + w, h + h});
        ans += l * w * h + perimeter;
    }
    return ans;
}

void Day2::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 2 Part 1: {}", util::format_variant(p1));
    }
    else
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 2 Part 2: {}", util::format_variant(p2));
    }
}
void Day2::run_test(int part)
{
    if (part == 1)
    {
        auto p1 = Part2("1x1x10");
        std::println("[TESTING] Day 2 Part 1: {}", util::format_variant(p1));
    }
    else
    {
        auto p2 = Part2("1x1x10");
        std::println("[TESTING] Day 2 Part 2: {}", util::format_variant(p2));
    }
}
