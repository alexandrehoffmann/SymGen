#include <SymGen/Targets/Dependency.hpp>

#include <tuple>

#include <SymGen/Package.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>

namespace symgen
{

Dependency::Dependency(const Package& p_package) noexcept
    : m_name(p_package.getName())
{
}

Dependency::Dependency(const Package& p_package, const ProjectOption& p_projectOption) noexcept
    : m_name(p_package.getName())
    , m_projectOption(p_projectOption)
{
}

Dependency::Dependency(const AbstractTarget& p_abstractTarget) noexcept
    : m_name(p_abstractTarget.getName())
{
}

Dependency::Dependency(const AbstractTarget& p_abstractTarget, const ProjectOption& p_projectOption) noexcept
    : m_name(p_abstractTarget.getName())
    , m_projectOption(p_projectOption)
{
}

bool operator<(const Dependency& p_lhs, const Dependency& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
}

} // namespace symgen