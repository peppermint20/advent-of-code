#include "days.hpp"

#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"
#include "day4.hpp"
#include "day5.hpp"
#include "day6.hpp"
#include "day7.hpp"
#include "day8.hpp"

#include <filesystem>
namespace fs = std::filesystem;
Days::Days()
{
    const fs::path root = AOC_ROOT_DIR;

    m_map[1] = std::make_unique<Day1>((root / "inputs/day1.txt").string());
    m_map[2] = std::make_unique<Day2>((root / "inputs/day2.txt").string());
    m_map[3] = std::make_unique<Day3>((root / "inputs/day3.txt").string());
    m_map[4] = std::make_unique<Day4>((root / "inputs/day4.txt").string());
    m_map[5] = std::make_unique<Day5>((root / "inputs/day5.txt").string());
    m_map[6] = std::make_unique<Day6>((root / "inputs/day6.txt").string());
    m_map[7] = std::make_unique<Day7>((root / "inputs/day7.txt").string());
    m_map[8] = std::make_unique<Day8>((root / "inputs/day8.txt").string());
}
void Days::run(int day, int part)
{
    if (m_map.contains(day))
    {
        m_map[day]->run(part);
    }
    else
    {
        std::println("[ERROR]: Day {} is not updated in src/days.cpp", day);
        std::exit(1);
    }
}
void Days::run_test(int day, int part)
{
    if (m_map.contains(day))
    {
        m_map[day]->run_test(part);
    }
    else
    {
        std::println("[ERROR]: Day {} is not updated in src/days.cpp", day);
        std::exit(1);
    }
}

size_t Days::getSize() const
{
    return m_map.size();
}
