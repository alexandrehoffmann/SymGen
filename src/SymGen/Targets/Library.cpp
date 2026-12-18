#include <SymGen/Targets/Library.hpp>

#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTargetWithSources.hpp>

namespace symgen
{

Library::Library(std::string p_name, Type p_type) noexcept
    : AbstractTargetWithSources(std::move(p_name))
    , m_type(p_type)
{
}

Library::Library(std::string p_name, const ProjectOption& p_projectOption, Type p_type) noexcept
    : AbstractTargetWithSources(std::move(p_name), p_projectOption)
    , m_type(p_type)
{
}

File Library::declare(File p_file) const
{
  p_file.writeln("add_library({} {})", getName(), m_type);
  return p_file;
}

} // namespace symgen
