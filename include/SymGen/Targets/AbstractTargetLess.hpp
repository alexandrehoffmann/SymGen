#ifndef SYMGEN_TARGETS_ABSTRACT_TARGET_LESS_HPP
#define SYMGEN_TARGETS_ABSTRACT_TARGET_LESS_HPP

#include <string_view>

#include <SymGen/Targets/AbstractTarget.hpp>

namespace symgen
{

/**
 * @brief Comparison functor for AbstractTarget objects.
 *
 * Provides transparent comparison operators for AbstractTarget and std::string_view.
 */
struct AbstractTargetLess
{
  using is_transparent = void;

  /**
   * @brief Compare two AbstractTarget objects by their names.
   * @param p_lhs The left-hand side AbstractTarget.
   * @param p_rhs The right-hand side AbstractTarget.
   * @return true if the name of p_lhs is less than the name of p_rhs, false otherwise.
   */
  constexpr bool operator()(const AbstractTarget& p_lhs, const AbstractTarget& p_rhs) const noexcept
  {
    return p_lhs.getName() < p_rhs.getName();
  }

  /**
   * @brief Compare an AbstractTarget object with a string view by the AbstractTarget's name.
   * @param p_lhs The left-hand side AbstractTarget.
   * @param p_rhs The right-hand side string view.
   * @return true if the name of p_lhs is less than p_rhs, false otherwise.
   */
  constexpr bool operator()(const AbstractTarget& p_lhs, std::string_view p_rhs) const noexcept { return p_lhs.getName() < p_rhs; }

  /**
   * @brief Compare a string view with an AbstractTarget object by the AbstractTarget's name.
   * @param p_lhs The left-hand side string view.
   * @param p_rhs The right-hand side AbstractTarget.
   * @return true if p_lhs is less than the name of p_rhs, false otherwise.
   */
  constexpr bool operator()(std::string_view p_lhs, const AbstractTarget& p_rhs) const noexcept { return p_lhs < p_rhs.getName(); }
};
} // namespace symgen

#endif // SYMGEN_TARGETS_ABSTRACT_TARGET_LESS_HPP