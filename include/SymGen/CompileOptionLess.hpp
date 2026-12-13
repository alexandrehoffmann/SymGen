#ifndef SYMGEN_COMPILE_OPTION_LESS_HPP
#define SYMGEN_COMPILE_OPTION_LESS_HPP

#include <optional>
#include <string_view>
#include <tuple>

#include <SymGen/CompileOption.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

/**
 * @brief Comparator for CompileOption objects.
 */
struct CompileOptionLess
{
  /**
   * @brief Represents a key for transparent comparisons.
   */
  struct TransparentKey
  {
    std::string_view name;
    std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
  };

  /**
   * @brief Indicates that the comparison functor supports transparent comparisons.
   */
  using is_transparent = void;

  /**
   * @brief Compares two CompileOption objects.
   * @param p_lhs The left-hand side CompileOption.
   * @param p_rhs The right-hand side CompileOption.
   * @return true if p_lhs is less than p_rhs, false otherwise.
   */
  bool operator()(const CompileOption& p_lhs, const CompileOption& p_rhs) const noexcept { return p_lhs < p_rhs; }

  /**
   * @brief Compares a CompileOption with a TransparentKey.
   * @param p_lhs The left-hand side CompileOption.
   * @param p_rhs The right-hand side TransparentKey.
   * @return true if p_lhs is less than p_rhs, false otherwise.
   */
  bool operator()(const CompileOption& p_lhs, TransparentKey p_rhs) const noexcept
  {
    return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getName()) < std::forward_as_tuple(p_rhs.m_projectOption, p_rhs.name);
  }

  /**
   * @brief Compares a TransparentKey with a CompileOption.
   * @param p_lhs The left-hand side TransparentKey.
   * @param p_rhs The right-hand side CompileOption.
   * @return true if p_lhs is less than p_rhs, false otherwise.
   */
  bool operator()(TransparentKey p_lhs, const CompileOption& p_rhs) const noexcept
  {
    return std::forward_as_tuple(p_lhs.m_projectOption, p_lhs.name) < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getName());
  }
};

} // namespace symgen

#endif // SYMGEN_COMPILE_OPTION_LESS_HPP
