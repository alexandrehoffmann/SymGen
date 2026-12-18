#ifndef SYMGEN_DIRECTORY_HPP
#define SYMGEN_DIRECTORY_HPP

#include <filesystem>
#include <flat_set>
#include <optional>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <tuple>

namespace symgen
{

/**
 * @brief Represents a directory in the project structure.
 */
class Directory
{
public:
  /**
   * @brief Constructs a Directory with the given path.
   * @param p_path The path of the directory.
   */
  explicit Directory(const std::filesystem::path& p_path) noexcept;

  /**
   * @brief Constructs a Directory with the given path.
   * @param p_path The path of the directory.
   */
  explicit Directory(std::filesystem::path&& p_path) noexcept;

  /**
   * @brief Constructs a Directory with the given path and project option.
   * @param p_path The path of the directory.
   * @param p_projectOption The project option associated with the directory.
   */
  Directory(const std::filesystem::path&, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Constructs a Directory with the given path and project option.
   * @param p_path The path of the directory.
   * @param p_projectOption The project option associated with the directory.
   */
  Directory(std::filesystem::path&&, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Adds a subdirectory to this directory.
   * @param p_subdirectory The subdirectory to add.
   */
  void addSubDirectory(Directory&& p_subdirectory) noexcept;

  /**
   * @brief Adds a subdirectory to this directory.
   * @param p_subdirectory The subdirectory to add.
   */
  void addSubDirectory(const Directory& p_subdirectory) noexcept;

  /**
   * @brief Gets the project option associated with this directory.
   * @return The project option if it exists, otherwise std::nullopt.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

  /**
   * @brief Writes the directory and its subdirectories to a CMakeLists.txt file.
   * @param p_file The file to write to.
   * @param p_isRecursive Whether to write subdirectories recursively.
   * @return The file after writing.
   */
  File writeToFile(File p_file, bool p_isRecursive = true) const;

  /**
   * @brief Gets the path of this directory.
   * @return The path of the directory.
   */
  const std::filesystem::path& getPath() const noexcept { return m_path; }

private:
  std::filesystem::path m_path;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
  std::flat_set<Directory> m_subdirectories;
};

inline bool operator<(const Directory& p_lhs, const Directory& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getPath())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getPath());
}

} // namespace symgen

#endif // SYMGEN_DIRECTORY_HPP
