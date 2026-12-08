#include "days.hpp"

#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"
#include "day4.hpp"
#include "day5.hpp"
#include "day6.hpp"

Days::Days()
{
    m_map[1] = std::make_unique<Day1>("./inputs/day1.txt");
    m_map[2] = std::make_unique<Day2>("./inputs/day2.txt");
    m_map[3] = std::make_unique<Day3>("./inputs/day3.txt");
    m_map[4] = std::make_unique<Day4>("./inputs/day4.txt");
    m_map[5] = std::make_unique<Day5>("./inputs/day5.txt");
    m_map[6] = std::make_unique<Day6>("./inputs/day6.txt");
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
