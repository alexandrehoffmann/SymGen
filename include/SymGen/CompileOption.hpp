#ifndef SYMGEN_COMPILE_OPTION_HPP
#define SYMGEN_COMPILE_OPTION_HPP

#include <cassert>
#include <optional>
#include <string>
#include <string_view>

#include <SymGen/Compiler.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

class CompileOption
{
public:
  CompileOption(Compiler compiler, std::string_view option) noexcept;

  CompileOption(Compiler compiler, std::string_view option, const ProjectOption& projectOption) noexcept;

  Compiler getCompiler() const noexcept { return m_compiler; }

  std::string_view getOption() const noexcept { return m_option; }

  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

private:
  Compiler m_compiler;
  std::string m_option;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

} // namespace symgen

#endif // SYMGEN_COMPILE_OPTION_HPP
