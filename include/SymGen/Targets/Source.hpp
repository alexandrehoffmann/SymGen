#ifndef SYMGEN_TARGETS_SOURCE_HPP
#define SYMGEN_TARGETS_SOURCE_HPP

#include <optional>
#include <string>
#include <string_view>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{

/**
 * @brief Represents a source file with an optional project option.
 */
class Source
{
public:
  /**
   * @brief Construct a new Source object with a name.
   * @param p_name The name of the source.
   */
  explicit Source(std::string_view p_name) noexcept;

  /**
   * @brief Construct a new Source object with a name and project option.
   * @param p_name The name of the source.
   * @param p_projectOption The project option associated with the source.
   */
  Source(std::string_view p_name, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Get the name of the source.
   * @return The name of the source.
   */
  std::string_view getName() const noexcept { return m_name; }

  /**
   * @brief Get the project option associated with the source.
   * @return The project option if it exists, otherwise std::nullopt.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

private:
  std::string m_name;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

bool operator<(const Source& p_lhs, const Source& p_rhs) noexcept;

} // namespace symgen

#endif // SYMGEN_TARGETS_SOURCE_HPP
