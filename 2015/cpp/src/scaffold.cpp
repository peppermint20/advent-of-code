#include "scaffold.hpp"

#include <filesystem>
#include <format>
#include <fstream>
#include <print>
namespace fs = std::filesystem;
Scaffold::Scaffold(int day) : m_day{day}
{
    if (m_day <= 0 || m_day >= 26)
    {
        std::println(stderr, "[ERROR]: Enter a day between 1-25");
        std::exit(EXIT_FAILURE);
    }
}

void Scaffold::printcwd()
{
    fs::path root = AOC_ROOT_DIR;
    std::println("CWD:{}", fs::current_path().string());
    std::println("ROOT:{}", root.string());
}


void Scaffold::create()
{
    std::println("[INFO]: Scaffolding day: {}", m_day);
    createHeader();
    createSrc();
    std::println("[INFO]: Scaffolded day: {} succesfully", m_day);
}

void Scaffold::createHeader()
{
    constexpr std::string_view Day    = "Day";
    constexpr std::string_view header = R"(#ifndef {0}{1}_HPP
#define {0}{1}_HPP
#include "IDay.hpp"
class {2}{1} : public IDay
{{
public:
    {2}{1}(std::string path);

    std::variant<uint64_t, int64_t, std::string> Part1(const std::string& input) override;
    std::variant<uint64_t, int64_t, std::string> Part2(const std::string& input) override;

    void run(int part) override;
    void run_test(int part) override;

public:
    std::string path;
}};

#endif
)";

    auto filename = std::format("{}/include/solution/day{}.hpp", AOC_ROOT_DIR, m_day);
    if (fs::exists(filename))
    {
        std::println(stderr, "[ERROR]: Can not scaffold an existing file!", filename);
    }
    else
    {
        std::ofstream file{filename};
        if (file.is_open())
        {
            file << std::format(header, "DAY", m_day, "Day");
            file.close();
        }
    }
}

void Scaffold::createSrc()
{
    constexpr std::string_view Day      = "Day";
    constexpr std::string_view cpp_file = R"(#include "{2}{1}.hpp"

#include "util.hpp"
        {3}{1}::{3}{1}(std::string path) : path{{std::move(path)}}
{{
}}
std::variant<uint64_t, int64_t, std::string> {3}{1}::Part1(const std::string& input)
{{
    return {{}};
}}
std::variant<uint64_t, int64_t, std::string> {3}{1}::Part2(const std::string& input)
{{
    return {{}};
}}

void {3}{1}::run(int part)
{{
    if (part == 1)
    {{
        auto p1 = Part1(util::read_input(path));
        std::println("Day N Part 1: {{}}", util::format_variant(p1));
    }}
    else if (part == 2)
    {{
        auto p2 = Part2(util::read_input(path));
        std::println("Day N Part 2: {{}}", util::format_variant(p2));
    }}
}}
void {3}{1}::run_test(int part)
{{
    if (part == 1)
    {{
        auto p1 = Part1(util::read_input(path));
        std::println("[TESTING] Day {1} Part 1: {{}}", util::format_variant(p1));
    }}
    else if (part == 2)
    {{
        auto p2 = Part2(util::read_input(path));
        std::println("[TESTING] Day {1} Part 2: {{}}", util::format_variant(p2));
    }}
}})";

    auto filename = std::format("{}/days/day{}.cpp", AOC_ROOT_DIR, m_day);
    if (fs::exists(filename))
    {
        std::println(stderr, "[ERROR]: Can not scaffold an existing file!", filename);
    }
    else
    {
        std::ofstream file{filename};
        if (file.is_open())
        {
            file << std::format(cpp_file, "DAY", m_day, "day", "Day");
            file.close();
        }
    }
}
