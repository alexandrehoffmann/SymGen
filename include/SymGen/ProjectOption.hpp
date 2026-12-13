#ifndef SYMGEN_PROJECT_OPTION_HPP
#define SYMGEN_PROJECT_OPTION_HPP

#include <functional>
#include <string>
#include <string_view>

#include <SymGen/OnOff.hpp>

namespace symgen
{

/**
 * @brief Represents a project option with a name, description, and default value.
 */
class ProjectOption
{
public:
  /**
   * @brief Constructs a ProjectOption with the given name, description, and default value.
   * @param p_name The name of the project option.
   * @param p_description The description of the project option.
   * @param p_defaultValue The default value of the project option (default is OFF).
   */
  ProjectOption(std::string_view p_name, std::string_view p_description, int p_defaultValue = OFF) noexcept;
  /**
   * @brief Returns the name of the project option.
   * @return The name of the project option.
   */
  std::string_view getName() const noexcept { return m_name; }

  /**
   * @brief Returns the description of the project option.
   * @return The description of the project option.
   */
  std::string_view getDescription() const noexcept { return m_description; }

  /**
   * @brief Returns the default value of the project option.
   * @return The default value of the project option.
   */
  int getDefaultValue() const noexcept { return m_defaultValue; }

private:
  std::string m_name;
  std::string m_description;
  int m_defaultValue;
};

bool operator==(const ProjectOption& p_lhs, const ProjectOption& p_rhs) noexcept;
bool operator<(const ProjectOption& p_lhs, const ProjectOption& p_rhs) noexcept;

using ProjectOptionCRef = std::reference_wrapper<const ProjectOption>;

} // namespace symgen

#endif // SYMGEN_PROJECT_OPTION_HPP
