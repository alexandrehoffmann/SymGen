#ifndef SYMGEN_COMPILER_FLAGS_HPP
#define SYMGEN_COMPILER_FLAGS_HPP

#include <array>

namespace symgen
{

namespace gcc
{

inline constexpr std::array BASIC_COMPILE_FLAGS = { "-Wall", "-Wextra", "-Wpedantic" };

inline constexpr std::array STRICT_COMPILE_FLAGS
    = { // Baseline (-pedantic-errors already implies -Wpedantic)
        "-Wall", "-Wextra", "-pedantic-errors", "-Werror",
        // Type safety / conversions
        "-Wconversion", "-Wsign-conversion", "-Warith-conversion", "-Wdouble-promotion", "-Wold-style-cast", "-Wuseless-cast",
        "-Wcast-align=strict", "-Wcast-qual", "-Wzero-as-null-pointer-constant", "-Wfloat-equal",
        // Correctness / logic
        "-Wshadow", "-Wnull-dereference", "-Wduplicated-cond", "-Wduplicated-branches", "-Wlogical-op", "-Wimplicit-fallthrough=5",
        "-Wformat=2", "-Wformat-signedness", "-Wformat-overflow=2", "-Wformat-truncation=2", "-Wundef", "-Walloca", "-Wcatch-value=3",
        "-Wplacement-new=2", "-Wtrampolines",
        // C++ class design
        "-Wnon-virtual-dtor", "-Woverloaded-virtual=2", "-Wsuggest-override", "-Wctor-dtor-privacy", "-Wstrict-null-sentinel", "-Wnoexcept",
        "-Wdeprecated-copy-dtor", "-Wconditionally-supported",
        // Hygiene
        "-Wextra-semi", "-Wredundant-decls", "-Wmissing-declarations", "-Wunused-macros", "-Wmismatched-tags", "-Wredundant-tags",
        "-Wmissing-include-dirs", "-Wdate-time", "-Wdisabled-optimization"
      };

} // namespace gcc

namespace clang
{

inline constexpr std::array BASIC_COMPILE_FLAGS = { "-Wall", "-Wextra", "-Wpedantic" };

inline constexpr std::array STRICT_COMPILE_FLAGS
    = { // Baseline
        "-Weverything", "-pedantic-errors", "-Werror",
        // Opt-outs: C++ standard compatibility noise
        "-Wno-c++98-compat-pedantic", "-Wno-pre-c++14-compat", "-Wno-pre-c++17-compat", "-Wno-pre-c++20-compat-pedantic",
        // Opt-outs: rarely actionable
        "-Wno-padded", "-Wno-weak-vtables", "-Wno-ctad-maybe-unsupported",
        // Opt-outs: conflict with common, legitimate patterns
        "-Wno-global-constructors", "-Wno-exit-time-destructors", "-Wno-switch-enum", "-Wno-covered-switch-default"
      };

} // namespace clang

namespace msvc
{

inline constexpr std::array BASIC_COMPILE_FLAGS = { "/Wall", "/WX", "/permissive-", "/diagnostics:caret" };

inline constexpr std::array STRICT_COMPILE_FLAGS
    = { // Baseline
        "/Wall", "/WX", "/permissive-", "/diagnostics:caret", "/utf-8", "/EHsc",
        // Conformance
        "/Zc:__cplusplus", "/Zc:preprocessor", "/Zc:inline", "/Zc:throwingNew", "/Zc:externConstexpr", "/Zc:referenceBinding",
        "/Zc:rvalueCast", "/Zc:strictStrings", "/Zc:ternary",
        // Don't warn about code you don't own
        "/external:anglebrackets", "/external:W0",
        // Opt-outs: informational, not defects
        "/wd4514", "/wd4710", "/wd4711",
        // Opt-outs: rarely actionable
        "/wd4820", "/wd5045",
        // Opt-outs: implicitly deleted special members (very noisy)
        "/wd4623", "/wd4625", "/wd4626", "/wd5026", "/wd5027",
        // Opt-out: conflicts with legitimate switch-over-enum patterns
        "/wd4061"
      };

} // namespace msvc

} // namespace symgen

#endif // SYMGEN_COMPILER_FLAGS_HPP