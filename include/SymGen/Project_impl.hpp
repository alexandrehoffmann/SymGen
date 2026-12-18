#ifndef SYMGEN_PROJECT_IMPL_HPP
#define SYMGEN_PROJECT_IMPL_HPP

#include <SymGen/Project.hpp>

#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <utility>

#include <SymGen/CompileOption.hpp>
#include <SymGen/Compiler.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/Misc/MatrixSpan.hpp>

namespace symgen
{

template <std::input_iterator Iterator, std::sentinel_for<Iterator> Sentinel>
  requires(std::same_as<std::iter_value_t<Iterator>, CompileOption>)
std::pair<File, Iterator> Project::writeCompileOptions(File p_file, Iterator p_first, Sentinel p_bound, bool p_isAmendment,
                                                       MatrixSpan<bool, COMPILER_COUNT, COMPILER_COUNT> p_commonOptions) const
{
  const auto isLast = [p_first, p_bound](Iterator p_it) -> bool
  { return p_it == p_bound or p_it->getProjectOption() != p_first->getProjectOption() or not areEnabledForSameCompilers(*p_it, *p_first); };

  const auto isEnabledForFirst = [p_first](Compiler p_compiler) -> bool { return p_first->isEnabledFor(p_compiler); };

  auto compilerList = ALL_COMPILERS | std::views::filter(isEnabledForFirst);

  for (const Compiler compiler : compilerList)
  {
    p_commonOptions[static_cast<size_t>(compilerList.front()), static_cast<size_t>(compiler)] = true;
    p_commonOptions[static_cast<size_t>(compiler), static_cast<size_t>(compilerList.front())] = true;
  }

  Iterator current = p_first;

  if (p_isAmendment)
  {
    p_file.writeln("list(APPEND {}{}{}_COMPILE_OPTIONS", m_cmakePrefix.value_or(""), m_cmakePrefix ? "_" : "", join(compilerList, "_AND_"));
  }
  else
  {
    p_file.writeln("set({}{}{}_COMPILE_OPTIONS", m_cmakePrefix.value_or(""), m_cmakePrefix ? "_" : "", join(compilerList, "_AND_"));
  }

  while (not isLast(current))
  {
    const Indent indent;

    Iterator next = std::ranges::next(current);
    p_file.writeln("{}{}", current->getName(), isLast(next) ? ")" : "");
    current = std::move(next);
  }

  return std::pair(std::move(p_file), std::move(current));
}

} // namespace symgen

#endif // SYMGEN_PROJECT_IMPL_HPP