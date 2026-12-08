#ifndef DAYS_HPP
#define DAYS_HPP
#include "IDay.hpp"

#include <memory>
#include <unordered_map>

class Days
{
public:
    Days();

    std::unordered_map<int, std::unique_ptr<IDay>> m_map;


public:
    void   run(int day, int part);
    void   run_test(int day, int part);
    size_t getSize() const;
};

#endif
