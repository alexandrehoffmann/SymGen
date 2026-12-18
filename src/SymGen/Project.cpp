#include <SymGen/Project.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <expected>
#include <filesystem>
#include <flat_set>
#include <format>
#include <functional>
#include <iterator>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

#include <SymGen/CompileOption.hpp>
#include <SymGen/CompileOptionLess.hpp>
#include <SymGen/Compiler.hpp>
#include <SymGen/Directory.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/Misc/JoinView.hpp>
#include <SymGen/Misc/MatrixSpan.hpp>
#include <SymGen/OnOff.hpp>
#include <SymGen/Package.hpp>
#include <SymGen/ProjectOption.hpp>
#include <SymGen/Targets/Interface.hpp>

namespace symgen
{

Project::Project(const Metadata& p_metadata)
    : m_metadata(p_metadata)
{
  addDefaultPackages();
  addDefaultCompileOptions();
  addDefaultSubDirectories();
  addDefaultInterfaces();
}

Project::Project(Metadata&& p_metadata)
    : m_metadata(std::move(p_metadata))
{
  addDefaultPackages();
  addDefaultCompileOptions();
  addDefaultSubDirectories();
  addDefaultInterfaces();
}

Project::Project(const Metadata& p_metadata, std::string p_cmakePrefix)
    : m_metadata(p_metadata)
    , m_cmakePrefix(std::move(p_cmakePrefix))
{
  addDefaultPackages();
  addDefaultCompileOptions();
  addDefaultSubDirectories();
  addDefaultInterfaces();
}

Project::Project(Metadata&& p_metadata, std::string p_cmakePrefix)
    : m_metadata(std::move(p_metadata))
    , m_cmakePrefix(std::move(p_cmakePrefix))
{
  addDefaultPackages();
  addDefaultCompileOptions();
  addDefaultSubDirectories();
  addDefaultInterfaces();
}

std::string Project::addPrefixTo(std::string_view p_varName) const
{
  const auto stringSize = [](std::string_view p_str) -> size_t { return p_str.size(); };

  const size_t retSize = p_varName.size() + 1 + m_cmakePrefix.transform(stringSize).value_or(size_t{});

  std::string ret;
  ret.reserve(retSize + 1);

  auto it = std::back_inserter(ret);

  if (m_cmakePrefix)
  {
    it = std::format_to(it, "{}_", *m_cmakePrefix);
  }
  std::format_to(it, "{}", p_varName);

  return ret;
}

void Project::addCompileOptions(std::span<const Compiler> p_compilers, std::span<const std::string> p_compileOptions) noexcept
{
  for (const std::string& compileOption : p_compileOptions)
  {
    const auto it = m_compileOptions.find(CompileOptionLess::TransparentKey{ compileOption });

    if (it != m_compileOptions.end())
    {
      CompileOption newOption(*it);
      newOption.enableFor(p_compilers);

      m_compileOptions.erase(it);
      m_compileOptions.emplace(std::move(newOption));
    }
    else
    {
      m_compileOptions.emplace(compileOption, p_compilers);
    }
  }
}

void Project::addCompileOptions(Compiler p_compiler, std::span<const std::string> p_compileOptions) noexcept
{
  addCompileOptions(std::array{ p_compiler }, p_compileOptions);
}

void Project::addCompileOptions(std::span<const Compiler> p_compilers, std::span<const std::string> p_compileOptions,
                                const ProjectOption& p_projectOption) noexcept
{
  const auto projectOption = m_options.insert(p_projectOption).first;

  for (const std::string& compileOption : p_compileOptions)
  {
    m_compileOptions.emplace(compileOption, p_compilers, *projectOption);
  }
}

void Project::addCompileOptions(Compiler p_compiler, std::span<const std::string> p_compileOptions,
                                const ProjectOption& p_projectOption) noexcept
{
  addCompileOptions(std::array{ p_compiler }, p_compileOptions, p_projectOption);
}

void Project::addDefaultPackages()
{
  ProjectOption buildDocOption(addPrefixTo("BUILD_DOC"), "Build Doxygen documentation", OFF);

  const auto it = m_options.insert(std::move(buildDocOption)).first;

  addPackage(Package({ "doxygen" }, *it));
}

void Project::addDefaultCompileOptions()
{
  const std::array<std::string, 2> clangGccSanitizers{ "-fsanitize=address,undefined", "-fno-omit-frame-pointer" };
  const std::array<std::string, 1> msvCSanitizers{ "/fsanitize=address" };

  ProjectOption enableSanitizersOption(addPrefixTo("ENABLE_SANITIZERS"), "Enable sanitizers", OFF);

  const auto it = m_options.insert(std::move(enableSanitizersOption)).first;

  addCompileOptions(std::array{ Compiler::GCC, Compiler::CLANG }, clangGccSanitizers, *it);
  addCompileOptions(Compiler::MSVC, msvCSanitizers, *it);
}

void Project::addDefaultSubDirectories()
{
  ProjectOption buildSubDirsOption(addPrefixTo("BUILD_DEMO"), std::format("Build demos for {}", m_metadata.name), OFF);
  ProjectOption buildTestsOption(addPrefixTo("BUILD_TESTS"), std::format("Build tests for {}", m_metadata.name), OFF);

  const auto demoIt = m_options.insert(std::move(buildSubDirsOption)).first;
  const auto testsIt = m_options.insert(std::move(buildTestsOption)).first;

  addSubDirectory(Directory(m_rootDirectory.getPath() / "demos", *demoIt));
  addSubDirectory(Directory(m_rootDirectory.getPath() / "tests", *testsIt));
}

void Project::addDefaultInterfaces()
{
  Interface optionsInterface(addPrefixTo("options"));
  Interface includeInterface(addPrefixTo("include"));

  m_rootDirectory.addInterface(std::move(optionsInterface));
  m_rootDirectory.addInterface(std::move(includeInterface));
}

std::optional<ProjectOptionCRef> Project::getOption(std::string_view p_optionName) const noexcept
{
  const auto it = m_options.find(p_optionName);
  if (it != m_options.end())
  {
    return *it;
  }
  return std::nullopt;
}

auto Project::writeToFile(const std::filesystem::path& p_filePath) const -> std::expected<void, ProjectWriteError>
{
  File file(p_filePath);
  if (not file.isOpen())
  {
    return std::unexpected(ProjectWriteError::CANT_OPEN_FILE);
  }

  return writeToFile(std::move(file));
}

auto Project::writeToFile(File p_file) const -> std::expected<void, ProjectWriteError>
{
  if (not p_file.isOpen())
  {
    return std::unexpected(ProjectWriteError::INVALID_FILE_HANDLE);
  }

  p_file.writeln("cmake_minimum_required(VERSION {})", CMAKE_MINIMUM_VERSION);
  p_file.writeln("");
  p_file.writeSection("Project metadata");
  p_file.writeln("");
  p_file.writeln("project({}", m_metadata.name);
  {
    const Indent indent;
    p_file.writeln("VERSION {}", m_metadata.version);
    p_file.writeln("DESCRIPTION \"{}\"", m_metadata.description);
    p_file.writeln("LANGUAGES {})", join(m_metadata.languages, " "));
  }

  p_file.writeln("");
  p_file.writeSection("Project options");
  p_file.writeln("");

  const std::size_t nameAlignLen
      = std::ranges::max(m_options | std::views::transform([](const ProjectOption& p_option) { return p_option.getName().size(); }));

  const std::size_t descAlignLen
      = std::ranges::max(m_options | std::views::transform([](const ProjectOption& p_option) { return p_option.getDescription().size(); }));

  for (const ProjectOption& option : m_options)
  {
    p_file.writeln("option({:<{}} {:<{}} {})", option.getName(), nameAlignLen, std::format("\"{}\"", option.getDescription()),
                   descAlignLen + 2, option.getDefaultValue() == ON ? "ON" : "OFF");
  }

  p_file.writeln("");
  p_file.writeSection("Packages");
  p_file.writeln("");

  constexpr auto packageWithGit = [](const Package& p_package) { return p_package.hasGitSource(); };

  for (const Package& package : m_packages | std::views::filter(std::not_fn(packageWithGit)))
  {
    p_file = writeFindPackage(std::move(p_file), package);
  }
  for (const Package& package : m_packages | std::views::filter(packageWithGit))
  {
    p_file = writeFetchPackage(std::move(p_file), package);
  }

  for (const Package& package : m_packages | std::views::filter(packageWithGit))
  {
    p_file = writeMakeAvailable(std::move(p_file), package);
  }

  p_file.writeln("");
  p_file.writeSection("Compile options");
  p_file.writeln("");

  p_file = writeCompileOptions(std::move(p_file));

  // The rest of the file will be written by the root directory
  m_rootDirectory.writeToFile(std::move(p_file));

  return {};
}

File Project::writeCompileOptions(File p_file) const
{
  using Iterator = std::flat_set<CompileOption, CompileOptionLess>::const_iterator;

  Iterator current = std::ranges::begin(m_compileOptions);
  const Iterator bound = std::ranges::end(m_compileOptions);

  // First we write all compile options for all our compilers, gathering options that are common across compilers.
  // A matrix of common options is maintained to track which compilers share the same compile options.

  std::array<bool, COMPILER_COUNT * COMPILER_COUNT> commonOptions{};

  while (current != bound)
  {
    const std::optional<ProjectOptionCRef> projectOption = current->getProjectOption();
    if (projectOption)
    {
      p_file.writeln("if({})", projectOption->get().getName());
      {
        const auto isLastOfSection
            = [bound, projectOption](Iterator p_it) -> bool { return p_it == bound or p_it->getProjectOption() != projectOption; };
        const Indent indent;
        while (!isLastOfSection(current))
        {
          std::tie(p_file, current) = writeCompileOptions(std::move(p_file), current, bound, true, commonOptions);
          if (!isLastOfSection(current))
          {
            p_file.writeln("");
          }
        }
      }
      p_file.writeln("endif()");
      p_file.writeln("");
    }
    else
    {
      std::tie(p_file, current) = writeCompileOptions(std::move(p_file), current, bound, false, commonOptions);
      p_file.writeln("");
    }
  }

  // Now we gather common compile options

  const MatrixSpan<bool, COMPILER_COUNT, COMPILER_COUNT> commonOptionsMatrix(commonOptions);

  for (Compiler compiler : ALL_COMPILERS)
  {
    const auto hasCommonOptionsWithCompiler = [compiler, commonOptionsMatrix](Compiler p_other) -> bool
    { return commonOptionsMatrix[static_cast<size_t>(compiler), static_cast<size_t>(p_other)]; };

    auto commonWith = ALL_COMPILERS | std::views::filter(hasCommonOptionsWithCompiler);

    if (std::ranges::distance(commonWith) > 1)
    {
      p_file.writeln("list(list(APPEND {}{}{}_COMPILE_OPTIONS ${{{}{}{}_COMPILE_OPTIONS}}$)", m_cmakePrefix.value_or(""),
                     m_cmakePrefix ? "_" : "", compiler, m_cmakePrefix.value_or(""), m_cmakePrefix ? "_" : "", join(commonWith, "_AND_"));
    }
  }

  return p_file;
}

File Project::writeFindPackage(File p_file, const Package& p_package)
{
  if (p_package.getProjectOption())
  {
    p_file.writeln("if({})", p_package.getProjectOption()->get().getName());
    {
      const Indent indent;
      p_file.writeln("find_package({}{})", p_package.getName(), p_package.getFindPackageArguments());
    }
    p_file.writeln("endif()");
  }
  else
  {
    p_file.writeln("find_package({}{})", p_package.getName(), p_package.getFindPackageArguments());
  }
  return p_file;
}

File Project::writeFetchPackage(File p_file, const Package& p_package)
{
  p_file.writeln("FetchContent_Declare({})", p_package.getName());
  {
    const Indent indent;
    assert(p_package.getGitRepository() and "Git repository must be specified for FetchContent_Declare");
    p_file.writeln("GIT_REPOSITORY {}", *p_package.getGitRepository());
    p_file.writeln("GIT_TAG {}", p_package.getGitTag().value_or("main"));
    p_file.writeln("FIND_PACKAGE_ARGS {}", p_package.getFindPackageArguments());
  }
  return p_file;
}

File Project::writeMakeAvailable(File p_file, const Package& p_package)
{
  if (p_package.getProjectOption())
  {
    p_file.writeln("if({})", p_package.getProjectOption()->get().getName());
    {
      const Indent indent;
      p_file.writeln("FetchContent_MakeAvailable({})", p_package.getName());
    }
    p_file.writeln("endif()");
  }
  else
  {
    p_file.writeln("FetchContent_MakeAvailable({})", p_package.getName());
  }
  return p_file;
}

} // namespace symgen
