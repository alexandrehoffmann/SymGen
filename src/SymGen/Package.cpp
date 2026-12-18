#include "SymGen/Misc/JoinView.hpp"
#include <SymGen/Package.hpp>

#include <algorithm>
#include <format>
#include <functional>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{
Package::Package(const Metadata& p_metadata) noexcept
    : m_metadata(p_metadata)
{
}

Package::Package(Metadata&& p_metadata) noexcept
    : m_metadata(std::move(p_metadata))
{
}

Package::Package(const Metadata& p_metadata, const GitSource& p_gitSource) noexcept
    : m_metadata(p_metadata)
    , m_gitSource(p_gitSource)
{
}

Package::Package(Metadata&& p_metadata, GitSource&& p_gitSource) noexcept
    : m_metadata(std::move(p_metadata))
    , m_gitSource(std::move(p_gitSource))
{
}

Package::Package(const Metadata& p_metadata, const GitSource& p_gitSource, const ProjectOption& p_projectOption) noexcept
    : m_metadata(p_metadata)
    , m_gitSource(p_gitSource)
    , m_projectOption(p_projectOption)
{
}

Package::Package(Metadata&& p_metadata, GitSource&& p_gitSource, const ProjectOption& p_projectOption) noexcept
    : m_metadata(std::move(p_metadata))
    , m_gitSource(std::move(p_gitSource))
    , m_projectOption(p_projectOption)
{
}

Package::Package(const Metadata& p_metadata, const ProjectOption& p_projectOption) noexcept
    : m_metadata(p_metadata)
    , m_projectOption(p_projectOption)
{
}

Package::Package(Metadata&& p_metadata, const ProjectOption& p_projectOption) noexcept
    : m_metadata(std::move(p_metadata))
    , m_projectOption(p_projectOption)
{
}

std::string Package::getFindPackageArguments() const
{
  std::string findPackageArguments;

  auto it = std::back_inserter(findPackageArguments);
  // write version
  if (m_metadata.exactVersion)
  {
    it = std::format_to(it, " {} EXACT", *m_metadata.exactVersion);
  }
  else if (m_metadata.minVersion and m_metadata.maxVersion)
  {
    it = std::format_to(it, " {}...{}", m_metadata.minVersion.value_or(""), *m_metadata.maxVersion);
  }
  else if (m_metadata.minVersion)
  {
    it = std::format_to(it, " {}", *m_metadata.minVersion);
  }
  //
  if (m_metadata.isRequired)
  {
    it = std::format_to(it, " REQUIRED");
  }
  if (m_metadata.isQuiet)
  {
    it = std::format_to(it, " QUIET");
  }

  constexpr auto requiredFilter = [](const Component& p_component) -> bool { return p_component.isRequired; };
  constexpr auto optionalFilter = std::not_fn(requiredFilter);
  constexpr auto nameProjection = [](const Component& p_component) -> std::string_view { return p_component.name; };

  if (std::ranges::any_of(m_metadata.components, requiredFilter))
  {
    it = std::format_to(it, " COMPONENTS {}",
                        join(m_metadata.components | std::views::filter(requiredFilter) | std::views::transform(nameProjection), " "));
  }
  if (std::ranges::any_of(m_metadata.components, optionalFilter))
  {
    it = std::format_to(it, " OPTIONAL_COMPONENTS {}",
                        join(m_metadata.components | std::views::filter(optionalFilter) | std::views::transform(nameProjection), " "));
  }

  return findPackageArguments;
}

std::optional<std::string_view> Package::getGitRepository() const noexcept
{
  if (!m_gitSource)
    return std::nullopt;

  return std::string_view(m_gitSource->repository);
}

std::optional<std::string_view> Package::getGitTag() const noexcept
{
  if (!m_gitSource || !m_gitSource->tag)
    return std::nullopt;

  return std::string_view(*m_gitSource->tag);
}

} // namespace symgen
