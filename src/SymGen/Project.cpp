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
#include <utility>

#include <SymGen/CompileOption.hpp>
#include <SymGen/CompileOptionLess.hpp>
#include <SymGen/Compiler.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/Misc/JoinView.hpp>
#include <SymGen/OnOff.hpp>
#include <SymGen/Package.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

Project::Project(const Metadata& p_metadata)
    : m_metadata(p_metadata)
{
  addDefaultPackages();
  addDefaultCompileOptions();
}

Project::Project(Metadata&& p_metadata)
    : m_metadata(std::move(p_metadata))
{
  addDefaultPackages();
  addDefaultCompileOptions();
}

Project::Project(const Metadata& p_metadata, std::string_view p_cmakePrefix)
    : m_metadata(p_metadata)
    , m_cmakePrefix(p_cmakePrefix)
{
  addDefaultPackages();
  addDefaultCompileOptions();
}

Project::Project(Metadata&& p_metadata, std::string_view p_cmakePrefix)
    : m_metadata(std::move(p_metadata))
    , m_cmakePrefix(p_cmakePrefix)
{
  addDefaultPackages();
  addDefaultCompileOptions();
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
  for (const std::string_view compileOption : p_compileOptions)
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

  for (const std::string_view compileOption : p_compileOptions)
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
  const std::array<std::string, 2> clangGcc{ "-Wall", "-Wextra" };
  const std::array<std::string, 1> msvc{ "/W4" };

  addCompileOptions(std::array{ Compiler::GCC, Compiler::CLANG }, clangGcc);
  addCompileOptions(Compiler::MSVC, msvc);

  const std::array<std::string, 1> sanitizers{ "-fsanitize=address,undefined,memory" };
  const std::array<std::string, 1> msvCSanitizers{ "/fsanitize=address" };

  ProjectOption enableSanitizersOption(addPrefixTo("ENABLE_SANITIZERS"), "Enable sanitizers", OFF);

  const auto it = m_options.insert(std::move(enableSanitizersOption)).first;

  addCompileOptions(std::array{ Compiler::GCC, Compiler::CLANG }, sanitizers, *it);
  addCompileOptions(Compiler::MSVC, msvCSanitizers, *it);
}

std::optional<ProjectOptionCRef> Project::getOption(std::string_view p_optionName) const noexcept
{
  auto it = m_options.find(p_optionName);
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
    Indent indent;
    p_file.writeln("VERSION {}", m_metadata.version);
    p_file.writeln("DESCRIPTION {}", m_metadata.description);
    p_file.writeln("LANGUAGES {})", join(m_metadata.languages, " "));
  }

  p_file.writeln("");
  p_file.writeSection("Project options");
  p_file.writeln("");

  const std::size_t nameAlignLen
      = std::ranges::max(m_options | std::views::transform([](const ProjectOption& option) { return option.getName().size(); }));

  const std::size_t descAlignLen
      = std::ranges::max(m_options | std::views::transform([](const ProjectOption& option) { return option.getDescription().size(); }));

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
    writeFindPackage(p_file, package);
  }
  for (const Package& package : m_packages | std::views::filter(packageWithGit))
  {
    writeFetchPackage(p_file, package);
  }

  for (const Package& package : m_packages | std::views::filter(packageWithGit))
  {
    writeMakeAvailable(p_file, package);
  }

  p_file.writeln("");
  p_file.writeSection("Clang and GCC Compile options");
  p_file.writeln("");

  auto clangAndGccCompileOptions
      = m_compileOptions
        | std::views::filter([](const CompileOption& option) { return option.isEnabledFor(std::array{ Compiler::GCC, Compiler::CLANG }); });
  auto clangOnlyCompileOptions
      = m_compileOptions | std::views::filter([](const CompileOption& option) { return option.isOnlyEnabledFor(Compiler::CLANG); });
  auto gccOnlyCompileOptions
      = m_compileOptions | std::views::filter([](const CompileOption& option) { return option.isOnlyEnabledFor(Compiler::GCC); });
  auto msvcOnlyCompileOptions
      = m_compileOptions | std::views::filter([](const CompileOption& option) { return option.isOnlyEnabledFor(Compiler::MSVC); });

  writeCompileOption(p_file, "CLANG_AND_GCC", clangAndGccCompileOptions);
  writeCompileOption(p_file, "CLANG", clangOnlyCompileOptions);
  writeCompileOption(p_file, "GCC", gccOnlyCompileOptions);

  p_file.writeln("");
  p_file.writeSection("MSVC Compile options");
  p_file.writeln("");

  writeCompileOption(p_file, "MSVC", msvcOnlyCompileOptions);

  return {};
}

void Project::writeFindPackage(File& p_file, const Package& p_package)
{
  if (p_package.getProjectOption())
  {
    p_file.writeln("if({})", p_package.getProjectOption()->get().getName());
    {
      Indent indent;
      p_file.writeln("find_package({}{})", p_package.getName(), p_package.getFindPackageArguments());
    }
    p_file.writeln("endif()");
  }
  else
  {
    p_file.writeln("find_package({}{})", p_package.getName(), p_package.getFindPackageArguments());
  }
}

void Project::writeFetchPackage(File& p_file, const Package& p_package)
{
  p_file.writeln("FetchContent_Declare({})", p_package.getName());
  {
    Indent indent;
    assert(p_package.getGitRepository() && "Git repository must be specified for FetchContent_Declare");
    p_file.writeln("GIT_REPOSITORY {}", *p_package.getGitRepository());
    p_file.writeln("GIT_TAG {}", p_package.getGitTag().value_or("main"));
    p_file.writeln("FIND_PACKAGE_ARGS {}", p_package.getFindPackageArguments());
  }
}

void Project::writeMakeAvailable(File& p_file, const Package& p_package)
{
  if (p_package.getProjectOption())
  {
    p_file.writeln("if({})", p_package.getProjectOption()->get().getName());
    {
      Indent indent;
      p_file.writeln("FetchContent_MakeAvailable({})", p_package.getName());
    }
    p_file.writeln("endif()");
  }
  else
  {
    p_file.writeln("FetchContent_MakeAvailable({})", p_package.getName());
  }
}

} // namespace symgen
