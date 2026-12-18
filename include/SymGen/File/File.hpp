#ifndef SYMGEN_FILE_HPP
#define SYMGEN_FILE_HPP

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <format>

#include <SymGen/File/FileHandle.hpp>
#include <string_view>
#include <utility>

namespace symgen
{

/**
 * @brief Represents a file and provides methods for writing to it.
 */
class File
{
public:
  enum class Mode : uint8_t
  {
    READ_ONLY,
    WRITE_ONLY,
    READ_WRITE,
    APPEND,
  };

  constexpr File() noexcept = default;

  /**
   * @brief Constructs a File object from an existing FileHandle.
   * @param p_file The FileHandle to use.
   */
  explicit File(FileHandle p_file) noexcept
      : m_handle(std::move(p_file))
  {
  }

  /**
   * @brief Constructs a File object and opens the specified file for writing.
   * @param p_path The path of the file to open.
   * @param p_mode The mode in which to open the file.
   */
  explicit File(const std::filesystem::path& p_path, Mode p_mode = Mode::WRITE_ONLY) noexcept;

  /**
   * @brief Opens the specified file with the given mode.
   * @param p_path The path of the file to open.
   * @param p_mode The mode in which to open the file.
   * @return True if the file was successfully opened, false otherwise.
   */
  bool open(const std::filesystem::path& p_path, Mode p_mode = Mode::WRITE_ONLY) noexcept;

  /**
   * @brief Checks if the file is currently open.
   * @return True if the file is open, false otherwise.
   */
  bool isOpen() const noexcept { return static_cast<bool>(m_handle); }

  /**
   * @brief Closes the file if it is open.
   */
  void close() noexcept { m_handle.reset(); }

  /**
   * @brief Flushes the file's output buffer.
   * @return True if the flush was successful, false otherwise.
   */
  bool flush() noexcept { return std::fflush(m_handle.get()) == 0; }

  /**
   * @brief Writes a section header to the file.
   * @param p_sectionName The name of the section.
   * @param commentChar The character used for comments.
   */
  void writeSection(std::string_view p_sectionName, char p_commentChar = DEFAULT_COMMENT_CHAR);

  /**
   * @brief Writes a formatted line to the file.
   * @tparam Args The types of the format arguments.
   * @param p_fmt The format string.
   * @param p_args The format arguments.
   */
  template <typename... Args>
  void writeln(std::format_string<Args...> p_fmt, Args&&... p_args);

private:
  // cppcheck-suppress unusedStructMember ; false positive
  constexpr static char DEFAULT_COMMENT_CHAR = '#';
  // cppcheck-suppress unusedStructMember ; false positive
  constexpr static int DEFAULT_SECTION_HEADER_LENGTH = 80;
  // cppcheck-suppress unusedStructMember ; false positive
  constexpr static int DEFAULT_SECTION_LEFT_LENGTH = 4;
  // cppcheck-suppress unusedStructMember ; false positive
  constexpr static int DEFAULT_SECTION_RIGHT_LENGTH = 4;

  FileHandle m_handle = {};
};

} // namespace symgen

#include <SymGen/File/File_impl.hpp>

#endif // SYMGEN_FILE_HPP
