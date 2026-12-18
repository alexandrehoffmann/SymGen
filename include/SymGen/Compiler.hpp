#ifndef SYMGEN_COMPILER_HPP
#define SYMGEN_COMPILER_HPP

#include <array>
#include <cstddef>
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

constexpr std::array ALL_COMPILERS{ Compiler::GCC, Compiler::CLANG, Compiler::MSVC };
constexpr size_t COMPILER_COUNT = ALL_COMPILERS.size();

} // namespace symgen

template <>
struct std::formatter<symgen::Compiler, char>
{
  template <class ParseContext>
  // cppcheck-suppress functionStatic
  constexpr ParseContext::iterator parse(ParseContext& p_ctx) noexcept
  {
    return p_ctx.begin();
  }

  template <typename FormatContext>
  // cppcheck-suppress functionStatic
  constexpr FormatContext::iterator format(symgen::Compiler p_compiler, FormatContext& p_ctx) const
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
