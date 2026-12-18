#include <SymGen/Targets/AbstractTarget.hpp>

#include <string_view>
#include <tuple>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{

AbstractTarget::AbstractTarget(std::string p_name) noexcept
    : m_name(std::move(p_name))
{
}

AbstractTarget::AbstractTarget(std::string p_name, const ProjectOption& p_projectOption) noexcept
    : m_name(std::move(p_name))
    , m_projectOption(p_projectOption)
{
}

bool operator<(const AbstractTarget& p_lhs, const AbstractTarget& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
}

} // namespace symgen
