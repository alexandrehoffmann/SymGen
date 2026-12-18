#ifndef SYMGEN_TARGETS_EXECUTABLE_HPP
#define SYMGEN_TARGETS_EXECUTABLE_HPP

#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTargetWithSources.hpp>

namespace symgen
{

/**
 * @brief Represents an executable target in the build system.
 */
class Executable : public AbstractTargetWithSources
{
public:
  /**
   * @brief Construct an executable target with the given name.
   * @param p_name The name of the executable target.
   */
  explicit Executable(std::string_view p_name) noexcept;

  /**
   * @brief Construct an executable target with the given name and project option.
   * @param p_name The name of the executable target.
   * @param p_projectOption The project option to use.
   */
  Executable(std::string_view p_name, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Declare a file for the executable target.
   * @param p_file The file to declare.
   * @return The declared file.
   */
  File declare(File p_file) const override;
};
} // namespace symgen

#endif // SYMGEN_TARGETS_EXECUTABLE_HPP
