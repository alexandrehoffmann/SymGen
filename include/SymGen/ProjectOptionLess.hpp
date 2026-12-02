#ifndef SYMGEN_PROJECT_OPTION_LESS_HPP
#define SYMGEN_PROJECT_OPTION_LESS_HPP

#include <string_view>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{
/**
 * @brief Provides a comparison functor for ProjectOption objects based on their names.
 */
struct ProjectOptionLess
{
  /**
   * @brief Indicates that the comparison functor supports transparent comparisons.
   */
  using is_transparent = void;

  /**
   * @brief Compares two ProjectOption objects by their names.
   * @param p_lhs The left-hand side ProjectOption.
   * @param p_rhs The right-hand side ProjectOption.
   * @return True if the name of p_lhs is less than the name of p_rhs, false otherwise.
   */
  bool operator()(const ProjectOption& p_lhs, const ProjectOption& p_rhs) const noexcept { return p_lhs.getName() < p_rhs.getName(); }

  /**
   * @brief Compares a string view with a ProjectOption by name.
   * @param p_lhsName The left-hand side name.
   * @param p_rhs The right-hand side ProjectOption.
   * @return True if p_lhsName is less than the name of p_rhs, false otherwise.
   */
  bool operator()(std::string_view p_lhsName, const ProjectOption& p_rhs) const noexcept { return p_lhsName < p_rhs.getName(); }

  /**
   * @brief Compares a ProjectOption with a string view by name.
   * @param p_lhs The left-hand side ProjectOption.
   * @param p_rhsName The right-hand side name.
   * @return True if the name of p_lhs is less than p_rhsName, false otherwise.
   */
  bool operator()(const ProjectOption& p_lhs, std::string_view p_rhsName) const noexcept { return p_lhs.getName() < p_rhsName; }
};

} // namespace symgen

#endif // SYMGEN_PROJECT_OPTION_LESS_HPP
