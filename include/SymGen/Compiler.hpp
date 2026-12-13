#ifndef SYMGEN_COMPILER_HPP
#define SYMGEN_COMPILER_HPP

#include <cstdint>
#include <format>

namespace symgen
{

/**
 * @brief Represents different compilers.
 */
enum class Compiler : uint8_t
{
  GCC,
  CLANG,
  MSVC,
};

} // namespace symgen

template <>
struct std::formatter<symgen::Compiler, char>
{
  template <class ParseContext>
  // cppcheck-suppress functionStatic
  ParseContext::iterator parse(ParseContext& p_ctx) noexcept
  {
    return p_ctx.begin();
  }

  template <typename FormatContext>
  // cppcheck-suppress functionStatic
  FormatContext::iterator format(symgen::Compiler p_compiler, FormatContext& p_ctx) const noexcept
  {
    switch (p_compiler)
    {
    case symgen::Compiler::GCC:
      return std::format_to(p_ctx.out(), "GCC");
    case symgen::Compiler::CLANG:
      return std::format_to(p_ctx.out(), "CLANG");
    case symgen::Compiler::MSVC:
      return std::format_to(p_ctx.out(), "MSVC");
    default:
      return std::format_to(p_ctx.out(), "unknown");
    }
  }
};

#endif // SYMGEN_COMPILER_HPP
