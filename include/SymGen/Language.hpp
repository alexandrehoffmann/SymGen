#ifndef SYMGEN_LANGUAGES_HPP
#define SYMGEN_LANGUAGES_HPP

#include <cstdint>
#include <format>

namespace symgen
{

/**
 * @brief Represents a programming language.
 */
enum class Language : uint8_t
{
  C,
  CXX
};

} // namespace symgen

/**
 * @brief Formatter specialization for symgen::Language.
 *
 * This allows symgen::Language to be used with std::format.
 */
template <>
struct std::formatter<symgen::Language, char>
{

  /**
   * @brief Parses the format specification for symgen::Language.
   * @tparam ParseContext The type of the parse context.
   * @param p_ctx The parse context.
   * @return An iterator to the end of the parsed text.
   */
  template <class ParseContext>
  // cppcheck-suppress functionStatic
  constexpr ParseContext::iterator parse(ParseContext& p_ctx) noexcept
  {
    return p_ctx.begin();
  }

  /**
   * @brief Formats a symgen::Language value for output.
   * @tparam FormatContext The type of the format context.
   * @param p_language The symgen::Language value to format.
   * @param p_ctx The format context.
   * @return An iterator to the end of the formatted text.
   */
  template <class FormatContext>
  // cppcheck-suppress functionStatic
  FormatContext::iterator format(const symgen::Language p_language, FormatContext& p_ctx) const
  {
    switch (p_language)
    {
    case symgen::Language::C:
      return std::format_to(p_ctx.out(), "C");
    case symgen::Language::CXX:
      return std::format_to(p_ctx.out(), "CXX");
    default:
      return std::format_to(p_ctx.out(), "unknown");
    }
  }
};

#endif // SYMGEN_LANGUAGES_HPP
