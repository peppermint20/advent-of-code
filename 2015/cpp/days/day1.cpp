#include "day1.hpp"

#include "util.hpp"

#include <print>


Day1::Day1(std::string path) : path{std::move(path)}
{
}

std::variant<uint64_t, int64_t, std::string> Day1::Part1(const std::string& input)
{
    int64_t sum{};
    for (const auto& c : input)
    {
        if (c == '(')
        {
            sum += 1;
        }
        else
        {
            sum -= 1;
        }
    }
    return std::to_string(sum);
}
std::variant<uint64_t, int64_t, std::string> Day1::Part2(const std::string& input)
{
    int64_t sum{};
    int64_t counter{};
    for (const auto& c : input)
    {
        if (sum == -1)
        {
            return std::to_string(counter);
        }
        if (c == '(')
        {
            sum += 1;
        }
        else
        {
            sum -= 1;
        }
        counter++;
    }
    return std::to_string(sum);
}

void Day1::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 1, Part 1 Answer: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 2, Part 2 Answer: {}", util::format_variant(p2));
    }
}

void Day1::run_test(int part)
{
}
