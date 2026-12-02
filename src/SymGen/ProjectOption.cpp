#include <SymGen/ProjectOption.hpp>

#include <string_view>

namespace symgen
{

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
ProjectOption::ProjectOption(std::string_view p_name, std::string_view p_description, int p_defaultValue) noexcept
    : m_name(p_name)
    , m_description(p_description)
    , m_defaultValue(p_defaultValue)
{
}

} // namespace symgen
