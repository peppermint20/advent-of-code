#ifndef SCAFFOLD_HPP
#define SCAFFOLD_HPP

/* USAGE

Scaffold scaffold{DAY} ... 




*/
class Scaffold
{
public:
    Scaffold(int day);
    void create();
    void printcwd();

private:
    void createHeader();
    void createSrc();
    int  m_day;
};

#endif
