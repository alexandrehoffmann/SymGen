#ifndef SYMGEN_TARGETS_ABSTRACT_TARGET_HPP
#define SYMGEN_TARGETS_ABSTRACT_TARGET_HPP

#include <optional>
#include <string>
#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

/**
 * @brief Abstract base class for all targets.
 *
 * This class provides the common interface and functionality for all target types.
 */
class AbstractTarget
{
public:
  AbstractTarget(const AbstractTarget&) = default;

  AbstractTarget(AbstractTarget&&) = default;

  /**
   * @brief Constructs an AbstractTarget with the given name.
   * @param p_name The name of the target.
   */
  explicit AbstractTarget(std::string_view p_name) noexcept;

  AbstractTarget(std::string_view p_name, const ProjectOption& p_projectOption) noexcept;

  virtual ~AbstractTarget() noexcept = default;

  AbstractTarget& operator=(const AbstractTarget&) noexcept = default;

  AbstractTarget& operator=(AbstractTarget&&) noexcept = default;

  /**
   * @brief Writes the target to the specified file.
   * @param p_file The file to write to.
   * @return The file after writing.
   */
  virtual File declare(File p_file) const = 0;

  /**
   * @brief Gets the name of the target.
   * @return The name of the target.
   */
  std::string_view getName() const noexcept { return m_name; }

  /**
   * @brief Gets the project option associated with the target.
   * @return The project option if available, otherwise std::nullopt.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

private:
  std::string m_name;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

bool operator<(const AbstractTarget& p_lhs, const AbstractTarget& p_rhs) noexcept;

} // namespace symgen

#endif // SYMGEN_TARGETS_ABSTRACT_TARGET_HPP
