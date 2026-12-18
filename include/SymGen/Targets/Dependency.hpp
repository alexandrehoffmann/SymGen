#ifndef SYMGEN_TARGETS_DEPENDENCY_HPP
#define SYMGEN_TARGETS_DEPENDENCY_HPP

#include <optional>
#include <string>
#include <string_view>

#include <SymGen/Package.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>

namespace symgen
{

class Dependency
{
public:
  /**
   * @brief Construct a Dependency from a Package.
   * @param p_package The package to create the dependency from.
   */
  explicit Dependency(const Package& p_package) noexcept;

  /**
   * @brief Construct a Dependency from a Package and a ProjectOption.
   * @param p_package The package to create the dependency from.
   * @param p_projectOption The project option associated with the dependency.
   */
  Dependency(const Package& p_package, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Construct a Dependency from an AbstractTarget.
   * @param p_abstractTarget The abstract target to create the dependency from.
   */
  explicit Dependency(const AbstractTarget& p_abstractTarget) noexcept;

  /**
   * @brief Construct a Dependency from an AbstractTarget and a ProjectOption.
   * @param p_abstractTarget The abstract target to create the dependency from.
   * @param p_projectOption The project option associated with the dependency.
   */
  Dependency(const AbstractTarget& p_abstractTarget, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Get the name of the dependency.
   * @return The name of the dependency as a string view.
   */
  std::string_view getName() const noexcept { return m_name; }

  /**
   * @brief Get the project option associated with the dependency.
   * @return The project option as an optional reference.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

private:
  std::string m_name;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

bool operator<(const Dependency& p_lhs, const Dependency& p_rhs) noexcept;

} // namespace symgen

#endif // SYMGEN_TARGETS_DEPENDENCY_HPP
