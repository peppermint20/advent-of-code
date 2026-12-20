#ifndef DAY8_HPP
#define DAY8_HPP
#include "IDay.hpp"
class Day8 : public IDay
{
public:
    Day8(std::string path);

    std::variant<uint64_t, int64_t, std::string> Part1(const std::string& input) override;
    std::variant<uint64_t, int64_t, std::string> Part2(const std::string& input) override;

    void run(int part) override;
    void run_test(int part) override;

public:
    std::string path;
};

#endif
