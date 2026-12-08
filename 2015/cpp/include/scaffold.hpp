#ifndef SCAFFOLD_HPP
#define SCAFFOLD_HPP
#include <format>
#include <fstream>
class Scaffold
{
public:
    Scaffold(int day);
    void create();

private:
    int m_day;
};

#endif
