#include <SymGen/ProjectOption.hpp>

#include <string_view>
#include <tuple>

namespace symgen
{

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
ProjectOption::ProjectOption(std::string_view p_name, std::string_view p_description, int p_defaultValue) noexcept
    : m_name(p_name)
    , m_description(p_description)
    , m_defaultValue(p_defaultValue)
{
}

bool operator==(const ProjectOption& p_lhs, const ProjectOption& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getName(), p_lhs.getDescription(), p_lhs.getDefaultValue())
         == std::forward_as_tuple(p_rhs.getName(), p_rhs.getDescription(), p_rhs.getDefaultValue());
}

bool operator<(const ProjectOption& p_lhs, const ProjectOption& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getName(), p_lhs.getDescription(), p_lhs.getDefaultValue())
         < std::forward_as_tuple(p_rhs.getName(), p_rhs.getDescription(), p_rhs.getDefaultValue());
}

} // namespace symgen
