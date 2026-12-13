#include "day7.hpp"

#include "util.hpp"

Day7::Day7(std::string path) : path{std::move(path)}
{
}
std::variant<uint64_t, int64_t, std::string> Day7::Part1(const std::string& input)
{
    std::map<std::string, std::string> lookup_map{};
    std::map<std::string, int64_t>     solved_map{};
    std::istringstream                 ss{input};
    for (std::string line; std::getline(ss, line);)
    {
        if (!line.empty())
        {
            auto lhs = line.substr(0, line.find("->"));
            auto rhs = line.substr(line.find("->") + 2);
            util::trim(lhs);
            util::trim(rhs);

            lookup_map[rhs] = lhs;
        }
    }

    for (auto& [key, vals] : lookup_map)
    {
        auto tokens = vals | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
        // Solve the token side by replacing blah blah continuosly ..
        for (const auto token : tokens)
        {
            if (solved_map.contains(token))
            {
                auto replace_sv = std::to_string(solved_map[token]);
                vals            = util::replace(vals, token, replace_sv);
            }
            else
            {
            }
        }
    }

    // NOT AND OR LSHIFT RSHIFT
    return {};
}
std::variant<uint64_t, int64_t, std::string> Day7::Part2(const std::string& input)
{
    return {};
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
)"};

        std::println("[TESTING] Day 7 Part 1: {}", util::format_variant(Part1(test1)));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("[TESTING] Day 7 Part 2: {}", util::format_variant(p2));
    }
}
