#ifndef SYMGEN_FILE_IMPL_HPP
#define SYMGEN_FILE_IMPL_HPP

#include <format>
#include <print>
#include <utility>

#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>

namespace symgen
{

template <typename... Args>
void File::writeln(std::format_string<Args...> p_fmt, Args&&... p_args)
{
  std::print(m_handle.get(), "{:{}}", "", Indent::getIndentation());
  std::println(m_handle.get(), p_fmt, std::forward<Args>(p_args)...);
}

} // namespace symgen

#endif // SYMGEN_FILE_IMPL_HPP
