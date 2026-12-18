#include <SymGen/Targets/Source.hpp>

#include <string_view>
#include <tuple>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{

Source::Source(std::string p_name) noexcept
    : m_name(std::move(p_name))
{
}

Source::Source(std::string p_name, const ProjectOption& p_projectOption) noexcept
    : m_name(std::move(p_name))
    , m_projectOption(p_projectOption)
{
}

bool operator<(const Source& p_lhs, const Source& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
}

} // namespace symgen
