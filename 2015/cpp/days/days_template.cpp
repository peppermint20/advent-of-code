#include "days_template.hpp"

#include "util.hpp"
DayN::DayN(std::string path) : path{std::move(path)}
{
}
std::variant<uint64_t, int64_t, std::string> DayN::Part1(const std::string& input)
{
    return {};
}
std::variant<uint64_t, int64_t, std::string> DayN::Part2(const std::string& input)
{
    return {};
}


void DayN::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day N Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day N Part 2: {}", util::format_variant(p2));
    }
}
void DayN::run_test(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("[TESTING] Day N Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("[TESTING] Day N Part 2: {}", util::format_variant(p2));
    }
}
