#ifndef SYMGEN_PROJECT_HPP
#define SYMGEN_PROJECT_HPP

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <flat_set>
#include <iterator>
#include <optional>
#include <ranges>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <utility>

#include <SymGen/CompileOption.hpp>
#include <SymGen/CompileOptionLess.hpp>
#include <SymGen/Compiler.hpp>
#include <SymGen/Directory.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/Language.hpp>
#include <SymGen/Misc/MatrixSpan.hpp>
#include <SymGen/OnOff.hpp>
#include <SymGen/Package.hpp>
#include <SymGen/PackageLess.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/ProjectOptionLess.hpp>

namespace symgen
{

class Project
{
public:
  enum class ProjectWriteError : uint8_t
  {
    CANT_OPEN_FILE,
    INVALID_FILE_HANDLE,
  };

  /**
   * @brief Holds the metadata information for a project.
   */
  struct Metadata
  {
    std::string name;                  // cppcheck-suppress unusedStructMember ; false positive
    std::string version;               // cppcheck-suppress unusedStructMember ; false positive
    std::string description;           // cppcheck-suppress unusedStructMember ; false positive
    std::flat_set<Language> languages; // cppcheck-suppress unusedStructMember ; false positive
  };

  /**
   * @brief Constructs a new Project object with the given metadata and programming language.
   * @param p_metadata The metadata of the project.
   */
  explicit Project(const Metadata& p_metadata);

  /**
   * @brief Constructs a new Project object with the given metadata using move semantics.
   * @param p_metadata The metadata of the project.
   */
  explicit Project(Metadata&& p_metadata);

  /**
   * @brief Constructs a new Project object with the given metadata and CMake prefix.
   * @param p_metadata The metadata of the project.
   * @param p_cmakePrefix The CMake prefix to use for all variables.
   */
  Project(const Metadata& p_metadata, std::string_view p_cmakePrefix);

  /**
   * @brief Constructs a new Project object with the given metadata and CMake prefix.
   * @param p_metadata The metadata of the project.
   * @param p_cmakePrefix The CMake prefix to use for all variables.
   */
  Project(Metadata&& p_metadata, std::string_view p_cmakePrefix);

  /**
   * @brief Adds a programming language to the project.
   * @param p_language The programming language to add.
   */
  void addLanguage(Language p_language) noexcept { m_metadata.languages.insert(p_language); }

  /**
   * @brief Adds a project option to the project.
   * @param p_option The project option to add.
   */
  void addOption(const ProjectOption& p_option) noexcept { m_options.insert(p_option); }

  /**
   * @brief Adds a project option to the project using move semantics.
   * @param p_option The project option to add.
   */
  void addOption(ProjectOption&& p_option) noexcept { m_options.insert(std::move(p_option)); }

  /**
   * @brief Adds a package to the project.
   * @param p_package The package to add.
   */
  void addPackage(const Package& p_package) noexcept { m_packages.insert(p_package); }

  /**
   * @brief Adds a package to the project using move semantics.
   * @param p_package The package to add.
   */
  void addPackage(Package&& p_package) noexcept { m_packages.insert(std::move(p_package)); }

  /**
   * @brief Adds compile options for the specified compiler.
   * @param p_compiler The compiler to which the options should be added.
   * @param p_compileOption The compile options to add for the specified compiler.
   */
  void addCompileOptions(Compiler p_compiler, std::span<const std::string> p_compileOption) noexcept;

  /**
   * @brief Adds compile options for the specified compilers.
   * @param p_compilers The compilers to which the options should be added.
   * @param p_compileOption The compile options to add for the specified compilers.
   */
  void addCompileOptions(std::span<const Compiler> p_compilers, std::span<const std::string> p_compileOption) noexcept;

  /**
   * @brief Adds compile options for the specified compiler that are conditional on a project option.
   * @param p_compiler The compiler to which the options should be added.
   * @param p_compileOption The compile options to add for the specified compiler.
   * @param p_projectOption The project option that controls whether these compile options are applied.
   */
  void addCompileOptions(Compiler p_compiler, std::span<const std::string> p_compileOption, const ProjectOption& p_projectOption) noexcept;

  /**
   * @brief Adds compile options for the specified compilers that are conditional on a project option.
   * @param p_compilers The compilers to which the options should be added.
   * @param p_compileOption The compile options to add for the specified compilers.
   * @param p_projectOption The project option that controls whether these compile options are applied.
   */
  void addCompileOptions(std::span<const Compiler> p_compilers, std::span<const std::string> p_compileOption,
                         const ProjectOption& p_projectOption) noexcept;
  /**
   * @brief Adds a subdirectory to the project.
   * @param p_subDirectory The subdirectory to add.
   */
  void addSubDirectory(const Directory& p_subDirectory) noexcept { m_rootDirectory.addSubDirectory(p_subDirectory); }

  /**
   * @brief Checks if the project has an option with the given name.
   * @param p_optionName The name of the project option to check.
   * @return True if the option exists, false otherwise.
   */
  bool hasOption(std::string_view p_optionName) const noexcept { return m_options.contains(p_optionName); }

  /**
   * @brief Checks if the project supports the given programming language.
   * @param p_language The programming language to check.
   * @return True if the language is supported, false otherwise.
   */
  bool hasLanguage(Language p_language) const noexcept { return std::ranges::contains(m_metadata.languages, p_language); }

  /**
   * @brief Retrieves a project option by its name.
   * @param p_optionName The name of the project option to retrieve.
   * @return An optional containing a reference to the project option if it exists, std::nullopt otherwise.
   */
  std::optional<ProjectOptionCRef> getOption(std::string_view p_optionName) const noexcept;

  /**
   * @brief Writes the project configuration to a file.
   * @param p_filePath The path to the file where the project configuration will be written.
   * @return An expected indicating success or containing a ProjectWriteError on failure.
   */
  std::expected<void, ProjectWriteError> writeToFile(const std::filesystem::path& p_filePath) const;

  /**
   * @brief Writes the project configuration to the given file.
   * @param p_file The file where the project configuration will be written.
   * @return An expected indicating success or containing a ProjectWriteError on failure.
   */
  std::expected<void, ProjectWriteError> writeToFile(File p_file) const;

private:
  // cppcheck-suppress unusedStructMember ; false positive
  static constexpr std::string_view CMAKE_MINIMUM_VERSION = "3.24";

  void addDefaultPackages();

  void addDefaultCompileOptions();

  void addDefaultSubDirectories();

  File writeCompileOptions(File p_file) const;

  template <std::input_iterator Iterator, std::sentinel_for<Iterator> Sentinel>
    requires(std::same_as<std::iter_value_t<Iterator>, CompileOption>)
  std::pair<File, Iterator> writeCompileOptions(File p_file, Iterator p_first, Sentinel p_bound, bool p_isAmendment,
                                                MatrixSpan<bool, COMPILER_COUNT, COMPILER_COUNT> p_commonOptions) const;

  static File writeFindPackage(File p_file, const Package& p_package);

  static File writeFetchPackage(File p_file, const Package& p_package);

  static File writeMakeAvailable(File p_file, const Package& p_package);

  std::string addPrefixTo(std::string_view p_varName) const;

  Metadata m_metadata;
  std::optional<std::string> m_cmakePrefix = std::nullopt;
  std::set<ProjectOption, ProjectOptionLess> m_options;
  std::flat_set<Package, PackageLess> m_packages;
  std::flat_set<CompileOption, CompileOptionLess> m_compileOptions;
  Directory m_rootDirectory{ std::filesystem::current_path() };
};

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

#endif // SYMGEN_PROJECT_HPP
