#ifndef SYMGEN_COMPILE_OPTION_HPP
#define SYMGEN_COMPILE_OPTION_HPP

#include <cassert>
#include <flat_set>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include <SymGen/Compiler.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

/**
 * @brief Represents a compile option for a project.
 */
class CompileOption
{
public:
  /**
   * @brief Constructs a compile option with the given compile option string and associated compiler.
   * @param p_name The compile option string.
   * @param p_compiler The associated compiler.
   */
  CompileOption(std::string_view p_name, Compiler p_compiler) noexcept;

  /**
   * @brief Constructs a compile option with the given compile option string and associated compilers.
   * @param p_name The compile option string.
   * @param p_compilers The associated compilers.
   */
  CompileOption(std::string_view p_name, std::span<const Compiler> p_compilers) noexcept;

  /**
   * @brief Constructs a compile option with the given compile option string, associated compiler, and associated project option.
   * @param p_name The compile option string.
   * @param p_compiler The associated compiler.
   * @param p_projectOption The associated project option.
   */
  CompileOption(std::string_view p_name, Compiler p_compiler, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Constructs a compile option with the given compile option string, associated compilers, and associated project option.
   * @param p_name The compile option string.
   * @param p_compilers The associated compilers.
   * @param p_projectOption The associated project option.
   */
  CompileOption(std::string_view p_name, std::span<const Compiler> p_compilers, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Gets the compile option name.
   * @return The compile option name.
   */
  std::string_view getName() const noexcept { return m_name; }

  /**
   * @brief Gets the associated project option, if any.
   * @return An optional containing the associated project option, or std::nullopt if none is set.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

  /**
   * @brief Enables this compile option for the specified compiler.
   * @param p_compiler The compiler for which to enable this option.
   */
  void enableFor(Compiler p_compiler) noexcept { m_compilers.insert(p_compiler); }

  /**
   * @brief Enables this compile option for the specified compilers.
   * @param p_compilers The compilers for which to enable this option.
   */
  void enableFor(std::span<const Compiler> p_compilers) noexcept { m_compilers.insert(p_compilers.begin(), p_compilers.end()); }

  /**
   * @brief Disables this compile option for the specified compiler.
   * @param p_compiler The compiler for which to disable this option.
   */
  void disableFor(Compiler p_compiler) noexcept { m_compilers.erase(p_compiler); }

  /**
   * @brief Disables this compile option for the specified compilers.
   * @param p_compilers The compilers for which to disable this option.
   */
  void disableFor(std::span<const Compiler> p_compilers) noexcept;

  /**
   * @brief Checks if this compile option is enabled for the specified compiler.
   * @param p_compiler The compiler to check.
   * @return True if the option is enabled for the compiler, false otherwise.
   */
  bool isEnabledFor(Compiler p_compiler) const noexcept { return m_compilers.contains(p_compiler); }

  /**
   * @brief Checks if this compile option is only enabled for the specified compiler.
   * @param p_compiler The compiler to check.
   * @return True if the option is only enabled for the specified compiler, false otherwise.
   */
  bool isOnlyEnabledFor(Compiler p_compiler) const noexcept { return m_compilers.contains(p_compiler) and m_compilers.size() == 1; }

  /**
   * @brief Checks if this compile option is enabled for all specified compilers.
   * @param p_compilers The compilers to check.
   * @return True if the option is enabled for all compilers, false otherwise.
   */
  bool isEnabledFor(std::span<const Compiler> p_compilers) const noexcept;

private:
  std::string m_name;
  std::flat_set<Compiler> m_compilers;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

bool operator==(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept;

bool operator<(const CompileOption& p_lhs, const CompileOption& p_rhs) noexcept;

} // namespace symgen

#endif // SYMGEN_COMPILE_OPTION_HPP
