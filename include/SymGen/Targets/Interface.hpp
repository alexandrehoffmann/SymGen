#ifndef SYMGEN_TARGETS_INTERFACE_HPP
#define SYMGEN_TARGETS_INTERFACE_HPP

#include <flat_set>
#include <span>
#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>
#include <SymGen/Targets/Dependency.hpp>
#include <utility>

namespace symgen
{

/**
 * @brief Represents an interface target in the build system.
 */
class Interface : public AbstractTarget
{
public:
  /**
   * @brief Construct an Interface target with the given name.
   * @param p_name The name of the interface target.
   */
  explicit Interface(std::string_view p_name) noexcept;

  /**
   * @brief Construct an Interface target with the given name and project option.
   * @param p_name The name of the interface target.
   * @param p_projectOption The project option associated with the interface target.
   */
  Interface(std::string_view p_name, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Add a dependency to the interface target.
   * @param p_dependency The dependency to add.
   */
  void addDependency(const Dependency& p_dependency) noexcept { m_dependencies.insert(p_dependency); }

  /**
   * @brief Add a dependency to the interface target using move semantics.
   * @param p_dependency The dependency to add.
   */
  void addDependency(Dependency&& p_dependency) noexcept { m_dependencies.insert(std::move(p_dependency)); }

  /**
   * @brief Add multiple dependencies to the interface target.
   * @param p_dependencies The dependencies to add.
   */
  void addDependencies(std::span<const Dependency> p_dependencies) noexcept;

  /**
   * @brief Get the dependencies of the interface target.
   * @return A span of the dependencies.
   */
  std::span<const Dependency> getDependencies() const noexcept { return m_dependencies; }

  /**
   * @brief Declare the interface target in a file.
   * @param p_file The file to declare the interface target in.
   * @return The file after declaring the interface target.
   */
  File declare(File p_file) const override;

public:
  std::flat_set<Dependency> m_dependencies;
};

} // namespace symgen

#endif // SYMGEN_TARGETS_INTERFACE_HPP
