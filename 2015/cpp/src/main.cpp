#include "days.hpp"
#include "scaffold.hpp"

#include <print>
#include <string>
void usage()
{
    std::println(stderr, "USAGE: aoc --day [number] --part [number] --test");
    std::println(stderr, "FLAGS");
    std::println(stderr, "-d, --day <num>");
    std::println(stderr, "-p, --part <num>");
    std::println(stderr, "--scaffold <day>");
    std::println(stderr, "--test");
}

void help()
{
    std::println(stderr, "FLAGS");
    std::println(stderr, "-d, --day <num>");
    std::println(stderr, "-p, --part <num>");
    std::println(stderr, "--scaffold <day>");
    std::println(stderr, "--test");
}

int main(int argc, char** argv)
{
    std::vector<std::string_view> args{argv, argv + argc};
    // ./main --day n --part n --test
    Days days{};
    int  day{1};
    int  part{1};
    int  scaffold_day{};
    bool test{};
    if (argc < 3)
    {
        usage();
        exit(1);
    }
    std::println("[INFO]: {}", args | std::views::drop(1));
    for (int i{}; i < argc; ++i)
    {
        // std::print("[INFO]: {}\n", args[i]);
        if (args[i] == "-d" || args[i] == "--day")
        {
            if (i + 1 < argc)
            {
                auto sv = args[i + 1];
                std::from_chars(sv.data(), sv.data() + sv.size(), day);
                if (day > days.getSize() || day < 1)
                {
                    std::println(stderr, "[ERROR]: DAY={} is invalid, current day completed is: {}", day, days.getSize());
                    std::exit(1);
                }
            }
        }
        else if (args[i] == "-p" || args[i] == "--part")
        {
            if (i + 1 < argc)
            {
                auto sv = args[i + 1];
                std::from_chars(sv.data(), sv.data() + sv.size(), part);
                if (part > 2 || part == 0)
                {
                    std::println(stderr, "[ERROR]: Part: {} is invalid, please enter 1 or 2 only", part);
                    std::exit(1);
                }
            }
        }
        else if (args[i] == "--test")
        {
            test = true;
            // std::println("[DEBUG]: TEST={}", test);
        }
        else if (args[i] == "--help")
        {
            help();
        }
        else if (args[i] == "--scaffold")
        {
            if (i + 1 < argc)
            {
                auto sv         = args[i + 1];
                auto [ptr, err] = std::from_chars(sv.data(), sv.data() + sv.size(), scaffold_day);
                if (err == std::errc())
                {
                    Scaffold scaffold{scaffold_day};
                    // scaffold.change_cwd();
                    scaffold.create();
                    return 1;
                }
                else
                {
                    std::println(stderr, "[ERROR]: Failed to provide arguments to --scaffold");
                    help();
                }
            }
        }
    }

    std::println("[RUNNING] FILE");
    if (test)
    {
        days.run_test(day, part);
    }
    else
    {
        days.run(day, part);
    }
    return 0;
}
