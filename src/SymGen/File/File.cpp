#include <SymGen/File/File.hpp>

#include <cstdio>
#include <filesystem>
#include <print>
#include <ranges>
#include <string_view>

// NOLINTBEGIN(cppcoreguidelines-owning-memory) : point of this class

namespace symgen
{

File::File(const std::filesystem::path& p_path, Mode p_mode) noexcept
{
  open(p_path, p_mode);
}

bool File::open(const std::filesystem::path& p_path, Mode p_mode) noexcept
{
  switch (p_mode)
  {
  case Mode::READ_ONLY:
    m_handle.reset(std::fopen(p_path.string().c_str(), "r"));
    break;
  case Mode::WRITE_ONLY:
    m_handle.reset(std::fopen(p_path.string().c_str(), "w"));
    break;
  case Mode::READ_WRITE:
    m_handle.reset(std::fopen(p_path.string().c_str(), "w+"));
    break;
  case Mode::APPEND:
    m_handle.reset(std::fopen(p_path.string().c_str(), "a"));
    break;
  default:
    m_handle.reset();
    break;
  }
  return isOpen();
}

void File::writeSection(std::string_view p_sectionName, char p_commentChar)
{
  // We intentionally discard indent
  constexpr int WIDTH = DEFAULT_SECTION_HEADER_LENGTH - DEFAULT_SECTION_LEFT_LENGTH - DEFAULT_SECTION_RIGHT_LENGTH;
  static_assert(WIDTH > 0);

  const auto line = std::views::repeat(p_commentChar, DEFAULT_SECTION_HEADER_LENGTH);

  std::println(m_handle.get(), "{:s}", line);
  std::println(m_handle.get(), "{:s}{:^{}}{:s}", std::views::repeat(p_commentChar, DEFAULT_SECTION_LEFT_LENGTH), p_sectionName, WIDTH,
               std::views::repeat(p_commentChar, DEFAULT_SECTION_RIGHT_LENGTH));
  std::println(m_handle.get(), "{:s}", line);
}

} // namespace symgen

// NOLINTEND(cppcoreguidelines-owning-memory)
