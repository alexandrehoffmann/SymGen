#include <SymGen/CompileOption.hpp>

#include <algorithm>
#include <span>
#include <string>
#include <tuple>
#include <utility>

#include <SymGen/Compiler.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

CompileOption::CompileOption(std::string p_name, Compiler p_compiler) noexcept
    : m_name(std::move(p_name))
{
  std::ranges::fill(m_isEnabledFor, false);
  enableFor(p_compiler);
}

CompileOption::CompileOption(std::string p_name, std::span<const Compiler> p_compilers) noexcept
    : m_name(std::move(p_name))
{
  std::ranges::fill(m_isEnabledFor, false);
  enableFor(p_compilers);
}

CompileOption::CompileOption(std::string p_name, Compiler p_compiler, const ProjectOption& p_projectOption) noexcept
    : m_name(std::move(p_name))
    , m_projectOption(ProjectOptionCRef(p_projectOption))
{
  std::ranges::fill(m_isEnabledFor, false);
  enableFor(p_compiler);
}

CompileOption::CompileOption(std::string p_name, std::span<const Compiler> p_compilers, const ProjectOption& p_projectOption) noexcept
    : m_name(std::move(p_name))
    , m_projectOption(ProjectOptionCRef(p_projectOption))
{
  std::ranges::fill(m_isEnabledFor, false);
  enableFor(p_compilers);
}

void CompileOption::enableFor(std::span<const Compiler> p_compilers) noexcept
{
  for (const Compiler& compiler : p_compilers)
  {
    enableFor(compiler);
  }
}

void CompileOption::disableFor(std::span<const Compiler> p_compilers) noexcept
{
  for (const Compiler& compiler : p_compilers)
  {
    disableFor(compiler);
  }
}

bool areEnabledForSameCompilers(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept
{
  return p_lhs.m_isEnabledFor == p_rhs.m_isEnabledFor;
}

bool operator==(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept
{
  return std::tie(p_lhs.m_projectOption, p_lhs.m_isEnabledFor, p_lhs.m_name)
         == std::tie(p_rhs.m_projectOption, p_rhs.m_isEnabledFor, p_rhs.m_name);
}

bool operator<(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept
{
  return std::tie(p_lhs.m_projectOption, p_lhs.m_isEnabledFor, p_lhs.m_name)
         < std::tie(p_rhs.m_projectOption, p_rhs.m_isEnabledFor, p_rhs.m_name);
}

} // namespace symgen
