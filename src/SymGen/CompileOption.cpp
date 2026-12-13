#include <SymGen/CompileOption.hpp>

#include <algorithm>
#include <span>
#include <string>
#include <string_view>
#include <tuple>

#include <SymGen/Compiler.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

CompileOption::CompileOption(std::string_view p_name, Compiler p_compiler) noexcept
    : m_name(p_name)
    , m_compilers{ p_compiler }
{
}

CompileOption::CompileOption(std::string_view p_name, std::span<const Compiler> p_compilers) noexcept
    : m_name(p_name)
    , m_compilers(p_compilers.begin(), p_compilers.end())
{
}

CompileOption::CompileOption(std::string_view p_name, Compiler p_compiler, const ProjectOption& p_projectOption) noexcept
    : m_name(p_name)
    , m_compilers{ p_compiler }
    , m_projectOption(ProjectOptionCRef(p_projectOption))
{
}

CompileOption::CompileOption(std::string_view p_name, std::span<const Compiler> p_compilers, const ProjectOption& p_projectOption) noexcept
    : m_name(p_name)
    , m_compilers(p_compilers.begin(), p_compilers.end())
    , m_projectOption(ProjectOptionCRef(p_projectOption))
{
}

void CompileOption::disableFor(std::span<const Compiler> p_compilers) noexcept
{
  for (const Compiler& compiler : p_compilers)
  {
    m_compilers.erase(compiler);
  }
}

bool CompileOption::isEnabledFor(std::span<const Compiler> p_compilers) const noexcept
{
  return std::ranges::all_of(p_compilers, [this](Compiler p_compiler) -> bool { return isEnabledFor(p_compiler); });
}

bool operator==(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName())
         == std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
}

bool operator<(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
}

} // namespace symgen