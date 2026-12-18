#ifndef SYMGEN_TARGETS_LIBRARY_HPP
#define SYMGEN_TARGETS_LIBRARY_HPP

#include <cstdint>
#include <format>
#include <string_view>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTargetWithSources.hpp>

namespace symgen
{

/**
 * @brief Represents a library target in the build system.
 */
class Library : public AbstractTargetWithSources
{
public:
  /**
   * @brief The type of the library (STATIC, SHARED, MODULE).
   */
  enum class Type : uint8_t
  {
    STATIC,
    SHARED,
    MODULE
  };

  /**
   * @brief Construct a new Library object with a name.
   * @param p_name The name of the target.
   * @param p_type The type of the library (STATIC, SHARED, MODULE).
   */
  explicit Library(std::string_view p_name, Type p_type = Type::STATIC) noexcept;

  /**
   * @brief Construct a new Library object with a name and project option.
   * @param p_name The name of the target.
   * @param p_projectOption The project option associated with the target.
   * @param p_type The type of the library (STATIC, SHARED, MODULE).
   */
  Library(std::string_view p_name, const ProjectOption& p_projectOption, Type p_type = Type::STATIC) noexcept;

  /**
   * @brief Get the type of the library.
   * @return The type of the library (STATIC, SHARED, MODULE).
   */
  Type getType() const noexcept;

  /**
   * @brief Declare the library target in the build system.
   * @param p_file The file to write the declaration to.
   * @return The updated file.
   */
  File declare(File p_file) const override;

private:
  // cppcheck-suppress unusedStructMember ; false positive
  Type m_type;
};

} // namespace symgen

/**
 * @brief Formatter specialization for symgen::Library::Type.
 */
template <>
struct std::formatter<symgen::Library::Type, char>
{
  /**
   * @brief Parse the format specifier (no-op in this case).
   * @param p_ctx The parse context.
   * @return The iterator to the beginning of the context.
   */
  template <typename ParseContext>
  // cppcheck-suppress functionStatic
  constexpr ParseContext::iterator parse(ParseContext& p_ctx) noexcept
  {
    return p_ctx.begin();
  }

  /**
   * @brief Format the library type as a string.
   * @param p_type The library type to format.
   * @param p_ctx The format context.
   * @return The iterator to the end of the formatted output.
   */
  template <typename FormatContext>
  // cppcheck-suppress functionStatic
  FormatContext::iterator format(symgen::Library::Type p_type, FormatContext& p_ctx) const
  {
    switch (p_type)
    {
    case symgen::Library::Type::STATIC:
      return std::format_to(p_ctx.out(), "STATIC");
    case symgen::Library::Type::SHARED:
      return std::format_to(p_ctx.out(), "SHARED");
    case symgen::Library::Type::MODULE:
      return std::format_to(p_ctx.out(), "MODULE");
    }
    return p_ctx.out(); // Fallback, should not reach here
  }
};

#endif // SYMGEN_TARGETS_LIBRARY_HPP
