#include <SymGen/Targets/Interface.hpp>

#include <span>
#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>
#include <SymGen/Targets/Dependency.hpp>

namespace symgen
{

Interface::Interface(std::string p_name) noexcept
    : AbstractTarget(std::move(p_name))
{
}

Interface::Interface(std::string p_name, const ProjectOption& p_projectOption) noexcept
    : AbstractTarget(std::move(p_name), p_projectOption)
{
}

void Interface::addDependencies(std::span<const Dependency> p_dependencies) noexcept
{
  for (const Dependency& dependency : p_dependencies)
  {
    m_dependencies.insert(dependency);
  }
}

File Interface::declare(File p_file) const
{
  p_file.writeln("add_library({} INTERFACE)", this->getName());
  return p_file;
}

} // namespace symgen
