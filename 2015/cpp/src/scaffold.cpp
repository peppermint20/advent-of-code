#include "scaffold.hpp"

Scaffold::Scaffold(int day) : m_day{day}
{
}

void Scaffold::create()
{
    std::string Day = "Day";

    std::string c = R"(#ifndef {} 
#define {}
#include "IDay.hpp"
class {} : public IDay
{{
public:
    {}(std::string path);

    std::variant<uint64_t, int64_t, std::string> Part1(const std::string& input) override;
    std::variant<uint64_t, int64_t, std::string> Part2(const std::string& input) override;

    void run(int part) override;
    void run_test(int part) override;

public:
    std::string path;
}};

#endif
)";

    std::vformat(std::string_view(c), std::make_format_args("DAY", "DAY", "DAY", "DAY"));
    std::ofstream file{std::format("./include/solution/day{}.hpp", m_day), std::ios::app | std::ios::trunc};
}
