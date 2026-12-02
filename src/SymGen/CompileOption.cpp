#include <SymGen/CompileOption.hpp>

#include <string>
#include <string_view>

#include <SymGen/Compiler.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{
CompileOption::CompileOption(Compiler compiler, std::string_view option) noexcept
    : m_compiler(compiler)
    , m_option(option)
{
}

CompileOption::CompileOption(Compiler compiler, std::string_view option, const ProjectOption& projectOption) noexcept
    : m_compiler(compiler)
    , m_option(option)
    , m_projectOption(ProjectOptionCRef(projectOption))
{
}

} // namespace symgen