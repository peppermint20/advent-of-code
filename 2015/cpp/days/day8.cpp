#include "day8.hpp"

#include "util.hpp"
namespace
{
} // namespace
Day8::Day8(std::string path) : path{std::move(path)}
{
}
std::variant<uint64_t, int64_t, std::string> Day8::Part1(const std::string& input)
{
    // std::println("{}", input);
    auto    lines = input | std::views::split('\n') | std::ranges::to<std::vector<std::string>>();
    int64_t in_memory_count{};
    int64_t string_code_count{0};
    for (const auto& line : lines)
    {
        string_code_count += line.size();
        std::string sv{line};
        for (int i{}; i < sv.size(); ++i)
        {
            if (sv.empty())
            {
                break;
            }
            char ch{sv[i]};
            if (ch == '\\')
            {
                if (i + 1 < sv.size() && sv[i + 1] == 'x')
                {
                    in_memory_count += 1;
                    i += 3;
                }
                else if (i + 1 < sv.size() && (sv[i + 1] == '\"' || sv[i + 1] == '\\'))
                {
                    in_memory_count += 1;
                    i += 1;
                }
            }
            else
            {
                in_memory_count++;
            }
        }
        in_memory_count -= 2;
        // std::println("Line: {}\nLine_size: {}\nmemory: {}\n", sv, line.size(), in_memory_count);
    }

    // std::println("total number of characters in string code: {}", string_code_count);
    // std::println("total number of characters in memory: {}", in_memory_count);
    int64_t ans = string_code_count - in_memory_count;
    return ans;
}
std::variant<uint64_t, int64_t, std::string> Day8::Part2(const std::string& input)
{
    // "" encodes to "\"\"", an increase from 2 characters to 6.
    // "abc" encodes to "\"abc\"", an increase from 5 characters to 9.
    // "aaa\"aaa" encodes to "\"aaa\\\"aaa\"", an increase from 10 characters to 16.
    // "\x27" encodes to "\"\\x27\"", an increase from 6 characters to 11.

    // std::println("{}", input);
    auto    lines = input | std::views::split('\n') | std::ranges::to<std::vector<std::string>>();
    int64_t original_string_code_count{0};
    int64_t new_string_code_count{0};

    for (const auto& line : lines)
    {
        original_string_code_count += line.size();
        std::string temp_string{};
        std::println("current_string: {}", line);
        std::println("current_string_size: {}", line.size());
        for (int i{1}; i < line.size() - 1; ++i)
        {
            // start of a token to parse
            if (line[i] == '\\')
            {
                temp_string += '\\';
                temp_string += line[i];
            }
            else if (line[i] == '\"')
            {
                temp_string += '\\';
                temp_string += line[i];
            }
            else
            {
                temp_string += line[i];
            }
        }

        std::string final_string = "\"\\\"" + temp_string + "\\\"\"";
        std::println("final_string: {}", final_string);
        std::println("final_string_size: {}", final_string.size());
        std::println("");
        new_string_code_count += final_string.size();
        // std::println("Line: {}\nLine_size: {}\nmemory: {}\n", sv, line.size(), in_memory_count);
    }

    // std::println("total number of characters in string code: {}", string_code_count);
    // std::println("total number of characters in memory: {}", in_memory_count);
    int64_t ans = new_string_code_count - original_string_code_count;
    return ans;
}

void Day8::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 8 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 8 Part 2: {}", util::format_variant(p2));
    }
}


void Day8::run_test(int part)
{
    auto expect_test_part1 = [this](std::string input, std::variant<uint64_t, int64_t, std::string> expected)
    {
        auto test = std::get<int64_t>(Part1(input));
        std::println("[TESTING] Expected: {}, got {}", std::get<int64_t>(expected), test);
    };

    auto expect_test_part2 = [this](std::string input, std::variant<uint64_t, int64_t, std::string> expected)
    {
        auto test = std::get<int64_t>(Part2(input));
        std::println("[TESTING] Expected: {}, got {}", std::get<int64_t>(expected), test);
    };

    // clang-format off
    std::vector<std::string> TEST_INPUTS{ 
        R"("")",
        R"("abc")",
        R"("aaa\"aaa")",
        R"("\x27")",
    };
    // clang-format on 

    if (part == 1)
    {
        std::string str = TEST_INPUTS | std::views::join_with('\n') | std::ranges::to<std::string>();
        expect_test_part1(str, 12);
    }
    else if (part == 2)
    {
        std::string str = TEST_INPUTS | std::views::join_with('\n') | std::ranges::to<std::string>();
        expect_test_part2(str, 19);
    }
}
