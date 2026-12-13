#ifndef UTIL_HPP
#define UTIL_HPP

#include <format>
#include <fstream>
#include <iterator>
#include <mdspan>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include <cstddef>
namespace util
{

// STRING RELATED
void ltrim(std::string& s);
void rtrim(std::string& s);
void trim(std::string& s);

std::string              replace(std::string src, std::string_view search, std::string_view replace_str);
std::string              read_input(const std::string& path);
std::vector<std::string> string_to_vec(const std::string& input, std::string_view delim);

template <typename... Ts>
std::string format_variant(const std::variant<Ts...>& v)
{
    return std::visit([](const auto& val) { return std::format("{}", val); }, v);
}

} // namespace util

#endif
