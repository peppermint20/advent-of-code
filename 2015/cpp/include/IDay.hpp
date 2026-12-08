#ifndef DAY_HPP
#define DAY_HPP

#include "util.hpp"

#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <variant>

#include <cmath>
#include <cstdint>
class IDay
{
public:
    virtual std::variant<uint64_t, int64_t, std::string> Part1(const std::string& input) = 0;
    virtual std::variant<uint64_t, int64_t, std::string> Part2(const std::string& input) = 0;
    virtual void                                         run(int part)                   = 0;
    virtual void                                         run_test(int part)              = 0;

    virtual ~IDay() = default;

private:
};


/*
*
class Day1 : public IDay
{
public:
    Day1(std::string input) : path{std::move(input)}
    {
    }

    uint64_t Part1(const std::string& input) override
    {
        return 0;
    }
    uint64_t Part2(const std::string& input) override
    {
        return 0;
    }
    uint64_t Part3(const std::string& input) override
    {
        return 0;
    }

    void run() override
    {
    }

    void run_test() override;

    std::string path;
};
    *
    */

#endif
