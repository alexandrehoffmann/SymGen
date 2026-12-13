#ifndef SYMGEN_PROJECT_IMPL_HPP
#define SYMGEN_PROJECT_IMPL_HPP

#include <SymGen/Project.hpp>

#include <concepts>
#include <iterator>
#include <optional>
#include <ranges>
#include <string_view>

#include <SymGen/CompileOption.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

template <std::ranges::input_range CompileOptions>
  requires(std::same_as<std::ranges::range_value_t<CompileOptions>, CompileOption>)
void Project::writeCompileOption(File& p_file, std::string_view p_label, CompileOptions& p_compileOptions) const
{
  auto current = std::ranges::begin(p_compileOptions);

  while (current != std::ranges::end(p_compileOptions))
  {
    const std::optional<ProjectOptionCRef> projectOption = current->getProjectOption();
    if (projectOption)
    {
      p_file.writeln("if({})", projectOption->get().getName());
      {
        Indent indent;
        p_file.writeln("set({} ${}$", p_label, p_label);
        current = writeCompileOption(p_file, current, std::ranges::end(p_compileOptions));
      }
      p_file.writeln("endif()");
      p_file.writeln("");
    }
    else
    {
      p_file.writeln("set({}", p_label);
      current = writeCompileOption(p_file, current, std::ranges::end(p_compileOptions));
      p_file.writeln("");
    }
  }
}

template <std::input_iterator Iterator, std::sentinel_for<Iterator> Sentinel>
  requires(std::same_as<std::iter_value_t<Iterator>, CompileOption>)
Iterator Project::writeCompileOption(File& p_file, Iterator p_first, Sentinel p_bound)
{
  Iterator current = p_first;
  while (current != p_bound && current->getProjectOption() == p_first->getProjectOption())
  {
    Iterator next = std::ranges::next(current);
    const bool isLast = (next == p_bound || next->getProjectOption() != current->getProjectOption());

    Indent indent;
    p_file.writeln("{}{}", current->getName(), isLast ? ")" : "");
    current = std::move(next);
  }
  return current;
}

} // namespace symgen

#endif // SYMGEN_PROJECT_IMPL_HPP
