#include "day5.hpp"

#include "util.hpp"

#include <algorithm>
#include <ranges>
Day5::Day5(std::string path) : path{std::move(path)}
{
}

std::set<char>             vowels{'a', 'e', 'i', 'o', 'u'};
std::set<std::string_view> bad_letters{"ab", "cd", "pq", "xy"};

bool has3Vowels(std::string_view input)
{
    auto count = std::ranges::count_if(input, [](auto c) { return vowels.contains(c); });
    return count >= 3;
}

bool hasBadLetters(std::string_view input)
{
    for (const auto letters : bad_letters)
    {
        if (input.contains(letters))
        {
            return true;
        }
    }
    return false;
}

bool hasRepeat(std::string_view input)
{
    for (int i{1}; i < input.size(); ++i)
    {
        if (input[i] == input[i - 1])
        {
            return true;
        }
    }
    return false;
}

std::variant<uint64_t, int64_t, std::string> Day5::Part1(const std::string& input)
{
    uint64_t count{};
    auto     lines = util::string_to_vec(input, "\n");

    for (const auto& line : lines)
    {
        if (has3Vowels(line) && !hasBadLetters(line) && hasRepeat(line))
        {
            count++;
        }
    }
    return count;
}


bool contains_pair(std::string_view sv)
{
    std::map<std::pair<char, char>, std::pair<int, int>> matching_pairs;

    for (int i{}; i < sv.size() - 1; ++i)
    {
        auto pair = std::make_pair(sv[i], sv[i + 1]);
        if (matching_pairs.contains(pair))
        {
            if (i == matching_pairs[pair].first || i == matching_pairs[pair].second)
            {
            }
            else
            {
                return true;
            }
        }
        else
        {
            matching_pairs[pair] = std::make_pair(i, i + 1);
        }
    }
    return false;
}

bool contains_triplet_pair(std::string_view sv)
{
    for (auto tuple : sv | std::views::adjacent<3>)
    {
        auto [t0, t1, t2] = tuple;
        if (t0 == t2)
        {
            return true;
        }
    }
    return false;
}
std::variant<uint64_t, int64_t, std::string> Day5::Part2(const std::string& input)
{
    uint64_t count{};
    auto     lines = util::string_to_vec(input, "\n");
    for (const auto& line : lines)
    {
        if (contains_pair(line) && contains_triplet_pair(line))
        {
            count++;
        }
    }
    return count;
}


void Day5::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 5 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {

        auto p2 = Part2(util::read_input(path));
        std::println("Day 5 Part 2: {}", util::format_variant(p2));
    }
}
void Day5::run_test(int part)
{
    if (part == 1)
    {
        auto p1 = Part1("ugknbfddgicrmopn");
        std::println("[TESTING]: Day 5 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto test1 = "qjhvhtzxzqqjkmpb";
        auto test2 = "xxyxx";
        auto test3 = "uurcxstgmygtbstg";
        auto test4 = "ieodomkazucvgmuy";
        auto test5 = "aaa";
        auto p2    = Part2(util::read_input(path));
        std::println("[TESTING]: Day 5 Part 2: {}, {}", test1, util::format_variant(Part2(test1)));
        std::println("[TESTING]: Day 5 Part 2: {}, {}", test2, util::format_variant(Part2(test2)));
        std::println("[TESTING]: Day 5 Part 2: {}, {}", test3, util::format_variant(Part2(test3)));
        std::println("[TESTING]: Day 5 Part 2: {}, {}", test4, util::format_variant(Part2(test4)));
        std::println("[TESTING]: Day 5 Part 2: {}, {}", test5, util::format_variant(Part2(test5)));
    }
}
