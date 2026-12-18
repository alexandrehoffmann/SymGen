#ifndef SYMGEN_TARGETS_ABSTRACT_TARGET_WITH_SOURCES_HPP
#define SYMGEN_TARGETS_ABSTRACT_TARGET_WITH_SOURCES_HPP

#include <SymGen/Targets/AbstractTarget.hpp>

#include <flat_set>
#include <span>
#include <string_view>
#include <utility>

#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/Dependency.hpp>
#include <SymGen/Targets/Source.hpp>

namespace symgen
{

/**
 * @brief Represents an abstract target that can have multiple sources.
 */
class AbstractTargetWithSources : public AbstractTarget
{
public:
  /**
   * @brief Construct a new AbstractTargetWithSources object with a name.
   * @param p_name The name of the target.
   */
  explicit AbstractTargetWithSources(std::string_view p_name) noexcept;

  /**
   * @brief Construct a new AbstractTargetWithSources object with a name and project option.
   * @param p_name The name of the target.
   * @param p_projectOption The project option associated with the target.
   */
  AbstractTargetWithSources(std::string_view p_name, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Add a source to the target.
   * @param p_source The source to add.
   */
  void addSource(const Source& p_source) noexcept { m_sources.insert(p_source); }

  /**
   * @brief Add a source to the target using move semantics.
   * @param p_source The source to add.
   */
  void addSource(Source&& p_source) noexcept { m_sources.insert(std::move(p_source)); }

  /**
   * @brief Add multiple sources to the target.
   * @param p_sources The sources to add.
   */
  void addSources(std::span<const Source> p_sources) noexcept;

  /**
   * @brief Add a public dependency to the target.
   * @param p_dependency The dependency to add.
   */
  void addPublicDependency(const Dependency& p_dependency) noexcept { m_publicDependencies.insert(p_dependency); }

  /**
   * @brief Add a public dependency to the target using move semantics.
   * @param p_dependency The dependency to add.
   */
  void addPublicDependency(Dependency&& p_dependency) noexcept { m_publicDependencies.insert(std::move(p_dependency)); }

  /**
   * @brief Add multiple public dependencies to the target.
   * @param p_dependencies The dependencies to add.
   */
  void addPublicDependencies(std::span<const Dependency> p_dependencies) noexcept;

  /**
   * @brief Add a private dependency to the target.
   * @param p_dependency The dependency to add.
   */
  void addPrivateDependency(const Dependency& p_dependency) noexcept { m_privateDependencies.insert(p_dependency); }

  /**
   * @brief Add a private dependency to the target using move semantics.
   * @param p_dependency The dependency to add.
   */
  void addPrivateDependency(Dependency&& p_dependency) noexcept { m_privateDependencies.insert(std::move(p_dependency)); }

  /**
   * @brief Add multiple private dependencies to the target.
   * @param p_dependencies The dependencies to add.
   */
  void addPrivateDependencies(std::span<const Dependency> p_dependencies) noexcept;

  /**
   * @brief Get the sources and dependencies of the target.
   * @return A span of the sources.
   */
  std::span<const Source> getSources() const noexcept { return m_sources; }

  /**
   * @brief Get the public dependencies of the target.
   * @return A span of the public dependencies.
   */
  std::span<const Dependency> getPublicDependencies() const noexcept { return m_publicDependencies; }

  /**
   * @brief Get the private dependencies of the target.
   * @return A span of the private dependencies.
   */
  std::span<const Dependency> getPrivateDependencies() const noexcept { return m_privateDependencies; }

private:
  std::flat_set<Source> m_sources;
  std::flat_set<Dependency> m_publicDependencies;
  std::flat_set<Dependency> m_privateDependencies;
};

} // namespace symgen

#endif // SYMGEN_TARGETS_ABSTRACT_TARGET_WITH_SOURCES_HPP
