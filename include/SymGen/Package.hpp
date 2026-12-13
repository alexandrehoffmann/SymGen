#ifndef SYMGEN_PACKAGE_HPP
#define SYMGEN_PACKAGE_HPP

#include <flat_set>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include <SymGen/ProjectOption.hpp>

namespace symgen
{

/**
 * @brief Represents a package with metadata, optional Git source, and optional project options.
 */
class Package
{
public:
  /**
   * @brief Represents a component of a package.
   */
  struct Component
  {
    std::string name;
    bool isRequired = false;
  };

  /**
   * @brief Represents the metadata of a package.
   */
  struct Metadata
  {
    std::string name;
    std::flat_set<Component> components = {};
    std::optional<std::string> exactVersion = std::nullopt;
    std::optional<std::string> minVersion = std::nullopt;
    std::optional<std::string> maxVersion = std::nullopt;
    bool isRequired = false;
    bool isQuiet = false;
  };

  /**
   * @brief Represents the Git source of a package.
   */
  struct GitSource
  {
    std::string repository;
    std::optional<std::string> tag = std::nullopt;
  };

  /**
   * @brief Constructs a package with the given metadata.
   * @param p_metadata The metadata of the package.
   */
  explicit Package(const Metadata& p_metadata) noexcept;

  explicit Package(Metadata&& p_metadata) noexcept;

  /**
   * @brief Constructs a package with the given metadata and Git source.
   * @param p_metadata The metadata of the package.
   * @param p_gitSource The Git source of the package.
   */
  Package(const Metadata& p_metadata, const GitSource& p_gitSource) noexcept;

  /**
   * @brief Constructs a package with the given metadata and Git source.
   * @param p_metadata The metadata of the package.
   * @param p_gitSource The Git source of the package.
   */
  Package(Metadata&& p_metadata, GitSource&& p_gitSource) noexcept;

  /**
   * @brief Constructs a package with the given metadata, Git source, and project option.
   * @param p_metadata The metadata of the package.
   * @param p_gitSource The Git source of the package.
   * @param p_projectOption The project option of the package.
   */
  Package(const Metadata& p_metadata, const GitSource& p_gitSource, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Constructs a package with the given metadata, Git source, and project option.
   * @param p_metadata The metadata of the package.
   * @param p_gitSource The Git source of the package.
   * @param p_projectOption The project option of the package.
   */
  Package(Metadata&& p_metadata, GitSource&& p_gitSource, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Constructs a package with the given metadata and project option.
   * @param p_metadata The metadata of the package.
   * @param p_projectOption The project option of the package.
   */
  Package(const Metadata& p_metadata, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Constructs a package with the given metadata and project option.
   * @param p_metadata The metadata of the package.
   * @param p_projectOption The project option of the package.
   */
  Package(Metadata&& p_metadata, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Retrieves the name of the package.
   * @return The name of the package.
   */
  std::string_view getName() const noexcept { return m_metadata.name; }

  /**
   * @brief Retrieves the arguments for the find_package command.
   * @return The arguments for the find_package command.
   */
  std::string getFindPackageArguments() const;

  /**
   * @brief Retrieves the components of the package.
   * @return A span of the components of the package.
   */
  std::span<const Component> getComponents() const noexcept { return m_metadata.components; }

  /**
   * @brief Retrieves the minimum version of the package.
   * @return The minimum version of the package, if specified.
   */
  std::optional<std::string_view> getMinVersion() const noexcept { return m_metadata.minVersion; }

  /**
   * @brief Retrieves the maximum version of the package.
   * @return The maximum version of the package, if specified.
   */
  std::optional<std::string_view> getMaxVersion() const noexcept { return m_metadata.maxVersion; }

  /**
   * @brief Retrieves the exact version of the package.
   * @return The exact version of the package, if specified.
   */
  std::optional<std::string_view> getExactVersion() const noexcept { return m_metadata.exactVersion; }

  /**
   * @brief Checks if the package is required.
   * @return True if the package is required, false otherwise.
   */
  bool isRequired() const noexcept { return m_metadata.isRequired; }

  /**
   * @brief Checks if the package is marked as quiet.
   * @return True if the package is quiet, false otherwise.
   */
  bool isQuiet() const noexcept { return m_metadata.isQuiet; }

  /**
   * @brief Checks if the package has a Git source.
   * @return True if the package has a Git source, false otherwise.
   */
  bool hasGitSource() const noexcept { return static_cast<bool>(m_gitSource); }

  /**
   * @brief Retrieves the Git repository of the package.
   * @return The Git repository of the package, if specified.
   */
  std::optional<std::string_view> getGitRepository() const noexcept;

  /**
   * @brief Retrieves the Git tag of the package.
   * @return The Git tag of the package, if specified.
   */
  std::optional<std::string_view> getGitTag() const noexcept;

  /**
   * @brief Retrieves the project option of the package.
   * @return The project option of the package, if specified.
   */
  std::optional<ProjectOptionCRef> getProjectOption() const noexcept { return m_projectOption; }

private:
  Metadata m_metadata;
  std::optional<GitSource> m_gitSource = std::nullopt;
  std::optional<ProjectOptionCRef> m_projectOption = std::nullopt;
};

} // namespace symgen

#endif // SYMGEN_PACKAGE_HPP
