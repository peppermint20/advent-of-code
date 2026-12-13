#include "util.hpp"


namespace util
{

void ltrim(std::string& s)
{
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char c) { return !std::isspace(c); }));
}
void rtrim(std::string& s)
{
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char c) { return !std::isspace(c); }).base(), s.end());
}
void trim(std::string& s)
{
    ltrim(s);
    rtrim(s);
}
std::string read_input(const std::string& path)
{
    std::ifstream input{path};
    std::string   str{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    if (str.empty())
    {
        std::println(stderr, "[ERROR] No input file read");
        exit(1);
    }
    trim(str);

    return str;
}

std::vector<std::string> string_to_vec(const std::string& input, std::string_view delim = "\n")
{
    // std::stringstream ss{input};

    // std::vector<std::string> xs{};
    // for (std::string line; std::getline(ss, line);)
    // {
    //     xs.push_back(line);
    // }

    return input | std::ranges::views::split(delim) |
           std::views::transform(
               [](auto&& rng)
               {
                   std::string_view sv{rng};
                   std::string      str{sv};
                   trim(str);
                   return str;
               }) |
           std::views::filter([](auto&& rng) { return !rng.empty(); }) | std::ranges::to<std::vector<std::string>>();
}


std::string replace(std::string src, std::string_view search, std::string_view replace_str)
{
    size_t pos = 0;
    while ((pos = src.find(search, pos) != std::string::npos))
    {
        src.replace(pos, search.length(), replace_str);
        pos += replace_str.length();
    }
    return src;
}

} // namespace util
