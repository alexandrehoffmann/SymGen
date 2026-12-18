#include <SymGen/Targets/Executable.hpp>

#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTargetWithSources.hpp>

namespace symgen
{

Executable::Executable(std::string_view p_name) noexcept
    : AbstractTargetWithSources(p_name)
{
}

Executable::Executable(std::string_view p_name, const ProjectOption& p_projectOption) noexcept
    : AbstractTargetWithSources(p_name, p_projectOption)
{
}

File Executable::declare(File p_file) const
{
  p_file.writeln("add_executable({})", getName());
  return p_file;
}

} // namespace symgen