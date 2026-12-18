#include <SymGen/ProjectOption.hpp>

#include <string>
#include <tuple>
#include <utility>

namespace symgen
{

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
ProjectOption::ProjectOption(std::string p_name, std::string p_description, int p_defaultValue) noexcept
    : m_name(std::move(p_name))
    , m_description(std::move(p_description))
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
