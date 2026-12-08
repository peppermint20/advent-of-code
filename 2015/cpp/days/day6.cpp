#include "day6.hpp"

#include "util.hpp"

#include <string>
Day6::Day6(std::string path) : path{std::move(path)}
{
}
namespace
{
struct Coordinates
{
    int x;
    int y;
};

enum class Flags
{
    OFF,
    ON,
    TOGGLE,
};
} // namespace

std::vector<uint16_t> read_all_nums(std::string_view sv)
{
    std::vector<uint16_t> nums_in_line(4);
    const char*           begin = sv.data();
    const char*           end   = sv.data() + sv.size();
    int                   val{};
    int                   counter{};
    while (begin < end)
    {
        auto [ptr, err] = std::from_chars(begin, end, val);
        if (err == std::errc())
        {
            nums_in_line[counter++] = (val);
        }
        while (ptr < end && !std::isdigit(*ptr))
        {
            ptr++;
        }
        begin = ptr;
    }
    return nums_in_line;
}

std::variant<uint64_t, int64_t, std::string> Day6::Part1(const std::string& input)
{

    uint64_t ans{};

    std::vector<uint64_t> grid(1000 * 1000);
    auto                  span = std::mdspan(grid.data(), 1000, 1000);

    std::vector<std::string> lines{util::string_to_vec(input, "\n")};

    for (const auto& [index, line] : std::views::enumerate(lines))
    {
        std::vector<uint16_t> nums_in_line{read_all_nums(line)};

        Coordinates start_coord{.x = nums_in_line[0], .y = nums_in_line[1]};
        Coordinates stop_coord{.x = nums_in_line[2], .y = nums_in_line[3]};
        Flags       flag{};

        if (line.starts_with("turn on"))
            flag = Flags::ON;
        else if (line.starts_with("turn off"))
            flag = Flags::OFF;
        else if (line.starts_with("toggle"))
            flag = Flags::TOGGLE;

        for (int i{start_coord.x}; i <= stop_coord.x; ++i)
        {
            for (int j{start_coord.y}; j <= stop_coord.y; ++j)
            {
                switch (flag)
                {
                    case Flags::ON:
                    {
                        span[i, j] = true;
                        break;
                    }
                    case Flags::OFF:
                    {
                        span[i, j] = false;
                        break;
                    }
                    case Flags::TOGGLE:
                    {
                        span[i, j] ^= true;
                        break;
                    }
                    default:
                    {
                        std::println(stderr, "PARSING ERROR in", __FILE_NAME__);
                        break;
                    }
                }
            }
        }
    }
    ans = std::ranges::count(grid, 1);
    return ans;
}
std::variant<uint64_t, int64_t, std::string> Day6::Part2(const std::string& input)
{

    uint64_t ans{};

    std::vector<uint64_t> grid(1000 * 1000);
    auto                  span = std::mdspan(grid.data(), 1000, 1000);

    std::vector<std::string> lines{util::string_to_vec(input, "\n")};

    for (const auto& [index, line] : std::views::enumerate(lines))
    {
        std::vector<uint16_t> nums_in_line{read_all_nums(line)};

        Coordinates start_coord{.x = nums_in_line[0], .y = nums_in_line[1]};
        Coordinates stop_coord{.x = nums_in_line[2], .y = nums_in_line[3]};
        Flags       flag{};

        if (line.starts_with("turn on"))
            flag = Flags::ON;
        else if (line.starts_with("turn off"))
            flag = Flags::OFF;
        else if (line.starts_with("toggle"))
            flag = Flags::TOGGLE;

        for (int i{start_coord.x}; i <= stop_coord.x; ++i)
        {
            for (int j{start_coord.y}; j <= stop_coord.y; ++j)
            {
                switch (flag)
                {
                    case Flags::ON:
                    {
                        span[i, j]++;
                        break;
                    }
                    case Flags::OFF:
                    {
                        if (span[i, j] != 0)
                        {
                            span[i, j]--;
                        }
                        break;
                    }
                    case Flags::TOGGLE:
                    {
                        span[i, j] += 2;
                        break;
                    }
                    default:
                    {
                        std::println(stderr, "PARSING ERROR in", __FILE_NAME__);
                        break;
                    }
                }
            }
        }
    }
    ans = std::ranges::fold_left(grid, 0, std::plus<>());
    std::println("{}", ans);
    return ans;
}


void Day6::run(int part)
{
    if (part == 1)
    {
        auto p1 = Part1(util::read_input(path));
        std::println("Day 6 Part 1: {}", util::format_variant(p1));
    }
    else if (part == 2)
    {
        auto p2 = Part2(util::read_input(path));
        std::println("Day 6 Part 2: {}", util::format_variant(p2));
    }
}
void Day6::run_test(int part)
{
    if (part == 1)
    {
        auto test1{
            R"(turn on 0,0 through 999,999
toggle 0,0 through 999,0
turn off 499,499 through 500,500
        )"};
        std::println("[TESTING] Day 6 Part 1: {}", util::format_variant(Part1(test1)));
    }
    else if (part == 2)
    {

        auto p2 = Part2(util::read_input(path));
        std::println("[TESTING] Day 6 Part 2: {}", util::format_variant(p2));
    }
}
