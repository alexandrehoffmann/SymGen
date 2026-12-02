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
struct std::formatter<symgen::Compiler>
{
  template <typename FormatContext>
  // cppcheck-suppress functionStatic
  FormatContext::iterator parse(FormatContext& ctx) noexcept
  {
    return ctx.out();
  }

  template <typename FormatContext>
  // cppcheck-suppress functionStatic
  FormatContext::iterator format(symgen::Compiler compiler, FormatContext& ctx) const noexcept
  {
    switch (compiler)
    {
    case symgen::Compiler::GCC:
      return std::format_to(ctx.out(), "GCC");
    case symgen::Compiler::CLANG:
      return std::format_to(ctx.out(), "CLANG");
    case symgen::Compiler::MSVC:
      return std::format_to(ctx.out(), "MSVC");
    default:
      return std::format_to(ctx.out(), "unknown");
    }
  }
};

#endif // SYMGEN_COMPILER_HPP
