#include "day7.hpp"

#include "util.hpp"

#include <functional>
Day7::Day7(std::string path) : path{std::move(path)}
{
}
namespace
{
int      count = 0;
uint16_t solve(const std::string& expression, std::map<std::string, std::string>& lookup_map)
{
    auto tokens = expression | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
    if (expression.contains("LSHIFT"))
    {
        // x LSHIFT val ...
        // return solve(x) LSHIFT solve(x)
        return solve(tokens[0], lookup_map) << solve(tokens[2], lookup_map);
    }
    else if (expression.contains("RSHIFT"))
    {
        // x RSHIFT val ...
        // return solve(x) RSHIFT solve(val);
        return solve(tokens[0], lookup_map) >> solve(tokens[2], lookup_map);
    }
    else if (expression.contains("NOT"))
    {
        // NOT x ...
        // return NOT solve(x);
        return ~solve(tokens[1], lookup_map);
    }
    else if (expression.contains("OR"))
    {
        // x OR y ...
        // return solve(x) OR solve(y);
        return solve(tokens[0], lookup_map) | solve(tokens[2], lookup_map);
    }
    else if (expression.contains("AND"))
    {
        // x AND y ...
        // return solve(x) AND solve(y);
        return solve(tokens[0], lookup_map) & solve(tokens[2], lookup_map);
    }
    else
    {
        if (std::isdigit(expression[0]))
        {
            return std::stoi(expression);
        }
        else
        {
            std::println("{}", count++);
            // return solve(lookup_map.at(expression), lookup_map);
            lookup_map[expression] = std::to_string(solve(lookup_map[expression], lookup_map));
        }
    }
    return std::stoi(lookup_map[expression]);
}
std::variant<uint64_t, int64_t, std::string> Part1Helper(const std::string& input, std::string wire)
{
    std::map<std::string, std::string> lookup_map{};
    std::istringstream                 ss{input};
    for (std::string line; std::getline(ss, line);)
    {
        if (!line.empty())
        {
            auto lhs = line.substr(0, line.find("->"));
            auto rhs = line.substr(line.find("->") + 2);
            util::trim(lhs);
            util::trim(rhs);
            auto tokens     = lhs | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
            lookup_map[rhs] = lhs;
        }
    }
    if (false)
    {
        for (const auto& [key, val] : lookup_map)
        {
            solve(key, lookup_map);
        }
        for (const auto& [key, val] : lookup_map)
        {
            std::println("{}: {}", key, val);
        }
    }
    if (lookup_map.contains(std::string(wire)))
    {
        auto ans = static_cast<uint64_t>(solve(wire, lookup_map));
        return std::format("Wire {} = {}", wire, ans);
    }
    return std::format("Wire does not exist: {}", wire);
    // NOT AND OR LSHIFT RSHIFT
}

std::variant<uint64_t, int64_t, std::string> Part2Helper(const std::string& input, std::string wire)
{
    std::map<std::string, std::string> lookup_map{};
    std::istringstream                 ss{input};
    for (std::string line; std::getline(ss, line);)
    {
        if (!line.empty())
        {
            auto lhs = line.substr(0, line.find("->"));
            auto rhs = line.substr(line.find("->") + 2);
            util::trim(lhs);
            util::trim(rhs);
            auto tokens     = lhs | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
            lookup_map[rhs] = lhs;
        }
    }
    lookup_map["b"] = std::to_string(16076);
    if (false)
    {
        for (const auto& [key, val] : lookup_map)
        {
            solve(key, lookup_map);
        }
        for (const auto& [key, val] : lookup_map)
        {
            std::println("{}: {}", key, val);
        }
    }
    if (lookup_map.contains(std::string(wire)))
    {
        auto ans = static_cast<uint64_t>(solve(wire, lookup_map));
        return std::format("Wire {} = {}", wire, ans);
    }
    return std::format("Wire does not exist: {}", wire);
    // NOT AND OR LSHIFT RSHIFT
}

} // namespace


std::variant<uint64_t, int64_t, std::string> Day7::Part1(const std::string& input)
{
    return Part1Helper(input, "a");
}

std::variant<uint64_t, int64_t, std::string> Day7::Part2(const std::string& input)
{
    return Part2Helper(input, "a");
}

void Day7::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 7 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 7 Part 2: {}", util::format_variant(p2));
    }
}
void Day7::run_test(int part)
{
    if (part == 1)
    {
        auto test1{
            R"(123 -> x
456 -> y
x AND y -> d
x OR y -> e
x LSHIFT 2 -> f
y RSHIFT 2 -> g
NOT x -> h
NOT y -> i
NOT d -> q
)"};

        std::println("[TESTING] Day 7 Part 1: {}", util::format_variant(Part1Helper(test1, "y")));
        std::println("[TESTING] Day 7 Part 1: {}", util::format_variant(Part1Helper(test1, "x")));
        std::println("[TESTING] Day 7 Part 1: {}", util::format_variant(Part1Helper(test1, "h")));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("[TESTING] Day 7 Part 2: {}", util::format_variant(p2));
    }
}
