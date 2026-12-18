#include <SymGen/Targets/AbstractTargetWithSources.hpp>

#include <span>
#include <string_view>

#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>
#include <SymGen/Targets/Dependency.hpp>
#include <SymGen/Targets/Source.hpp>

namespace symgen
{

AbstractTargetWithSources::AbstractTargetWithSources(std::string p_name) noexcept
    : AbstractTarget(std::move(p_name))
{
}

AbstractTargetWithSources::AbstractTargetWithSources(std::string p_name, const ProjectOption& p_projectOption) noexcept
    : AbstractTarget(std::move(p_name), p_projectOption)
{
}

void AbstractTargetWithSources::addSources(std::span<const Source> p_sources) noexcept
{
  for (const Source& source : p_sources)
  {
    m_sources.insert(source);
  }
}

void AbstractTargetWithSources::addPublicDependencies(std::span<const Dependency> p_dependencies) noexcept
{
  for (const Dependency& dependency : p_dependencies)
  {
    m_publicDependencies.insert(dependency);
  }
}

void AbstractTargetWithSources::addPrivateDependencies(std::span<const Dependency> p_dependencies) noexcept
{
  for (const Dependency& dependency : p_dependencies)
  {
    m_privateDependencies.insert(dependency);
  }
}

} // namespace symgen
