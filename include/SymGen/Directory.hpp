#ifndef SYMGEN_DIRECTORY_HPP
#define SYMGEN_DIRECTORY_HPP

#include <filesystem>
#include <flat_set>
#include <optional>
#include <tuple>
#include <utility>

#include <SymGen/File/File.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/AbstractTarget.hpp>
#include <SymGen/Targets/AbstractTargetLess.hpp>
#include <SymGen/Targets/Executable.hpp>
#include <SymGen/Targets/Interface.hpp>
#include <SymGen/Targets/Library.hpp>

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

  /**
   * @brief Adds an interface target to this directory.
   * @param p_interface The interface target to add.
   */
  void addInterface(Interface&& p_interface) noexcept { m_interfaces.insert(std::move(p_interface)); }

  /**
   * @brief Adds an interface target to this directory.
   * @param p_interface The interface target to add.
   */
  void addInterface(const Interface& p_interface) noexcept { m_interfaces.insert(p_interface); }

  /**
   * @brief Adds a library target to this directory.
   * @param p_library The library target to add.
   */
  void addLibrary(Library&& p_library) noexcept { m_libraries.insert(std::move(p_library)); }

  /**
   * @brief Adds a library target to this directory.
   * @param p_library The library target to add.
   */
  void addLibrary(const Library& p_library) noexcept { m_libraries.insert(p_library); }

  /**
   * @brief Adds an executable target to this directory.
   * @param p_executable The executable target to add.
   */
  void addExecutable(Executable&& p_executable) noexcept { m_executables.insert(std::move(p_executable)); }

  /**
   * @brief Adds an executable target to this directory.
   * @param p_executable The executable target to add.
   */
  void addExecutable(const Executable& p_executable) noexcept { m_executables.insert(p_executable); }

private:
  std::filesystem::path m_path;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
  std::flat_set<Directory> m_subdirectories;
  std::flat_set<Interface, AbstractTargetLess> m_interfaces;
  std::flat_set<Library, AbstractTargetLess> m_libraries;
  std::flat_set<Executable, AbstractTargetLess> m_executables;
};

inline bool operator<(const Directory& p_lhs, const Directory& p_rhs) noexcept
{
  return std::forward_as_tuple(p_lhs.getProjectOption(), p_lhs.getPath())
         < std::forward_as_tuple(p_rhs.getProjectOption(), p_rhs.getPath());
}

} // namespace symgen

#endif // SYMGEN_DIRECTORY_HPP
