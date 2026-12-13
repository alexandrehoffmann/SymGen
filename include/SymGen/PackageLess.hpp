#ifndef SYMGEN_PACKAGE_LESS_HPP
#define SYMGEN_PACKAGE_LESS_HPP

#include <string_view>
#include <tuple>

#include <SymGen/Package.hpp>

namespace symgen
{

/**
 * @brief A comparison functor for Package objects.
 */
struct PackageLess
{
  /**
   * @brief Indicates that this comparator supports heterogeneous comparisons.
   */
  using is_transparent = void;

  /**
   * @brief Compares two Package objects.
   * @param p_lhs The left-hand side Package object.
   * @param p_rhs The right-hand side Package object.
   * @note The comparison is based on the project option, Git source presence, and name.
   */
  constexpr bool operator()(const Package& p_lhs, const Package& p_rhs) const noexcept
  {
    return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.hasGitSource(), p_lhs.getName())
           < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.hasGitSource(), p_rhs.getName());
  }

  /**
   * @brief Compares a Package object with a string view representing the package name.
   * @param p_lhs The left-hand side Package object.
   * @param p_rhs The right-hand side package name.
   */
  constexpr bool operator()(const Package& p_lhs, std::string_view p_rhs) const noexcept { return p_lhs.getName() < p_rhs; }

  /**
   * @brief Compares a string view representing the package name with a Package object.
   * @param p_lhs The left-hand side package name.
   * @param p_rhs The right-hand side Package object.
   */
  constexpr bool operator()(std::string_view p_lhs, const Package& p_rhs) const noexcept { return p_lhs < p_rhs.getName(); }
};

} // namespace symgen

#endif // SYMGEN_PACKAGE_LESS_HPP