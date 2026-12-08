#include "day3.hpp"

#include "util.hpp"

#include <algorithm>
#include <ranges>
#include <set>
#include <utility>

using Coordinate = std::pair<int, int>;
Day3::Day3(std::string path) : path{std::move(path)}
{
}
std::variant<uint64_t, int64_t, std::string> Day3::Part1(const std::string& input)
{
    std::set<Coordinate> set{};

    Coordinate coordinate{};
    set.insert(coordinate);
    std::ranges::for_each(input,
                          [&](auto& ch)
                          {
                              if (ch == '^')
                                  coordinate.second++;
                              else if (ch == 'v')
                                  coordinate.second--;
                              else if (ch == '>')
                                  coordinate.first++;
                              else if (ch == '<')
                                  coordinate.first--;
                              set.insert(coordinate);
                          });
    return set.size();
}
std::variant<uint64_t, int64_t, std::string> Day3::Part2(const std::string& input)
{
    std::set<Coordinate> set{};

    Coordinate coordinate[2];
    int        counter{};
    std::ranges::for_each(input,
                          [&](auto& ch)
                          {
                              if (ch == '^')
                                  coordinate[counter].second++;
                              else if (ch == 'v')
                                  coordinate[counter].second--;
                              else if (ch == '>')
                                  coordinate[counter].first++;
                              else if (ch == '<')
                                  coordinate[counter].first--;
                              set.insert(coordinate[counter]);
                              counter = (counter + 1) % 2;
                          });
    return set.size();
}


void Day3::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 3 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 3 Part 2: {}", util::format_variant(p2));
    }
}
void Day3::run_test(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("[TESTING] Day 3 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2("^v^");
        std::println("[TESTING] Day 3 Part 2: {}", util::format_variant(p2));
    }
}
