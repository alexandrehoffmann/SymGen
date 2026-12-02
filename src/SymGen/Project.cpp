#include <SymGen/Project.hpp>

#include <algorithm>
#include <cstddef>
#include <expected>
#include <filesystem>
#include <format>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/Misc/JoinView.hpp>
#include <SymGen/OnOff.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

Project::Project(const Metadata& p_metadata)
    : m_metadata(p_metadata)
{
  addDefaultOptions();
}

Project::Project(Metadata&& p_metadata)
    : m_metadata(std::move(p_metadata))
{
  addDefaultOptions();
}

Project::Project(const Metadata& p_metadata, std::string_view p_cmakePrefix)
    : m_metadata(p_metadata)
    , m_cmakePrefix(p_cmakePrefix)
{
  addDefaultOptions();
}

Project::Project(Metadata&& p_metadata, std::string_view p_cmakePrefix)
    : m_metadata(std::move(p_metadata))
    , m_cmakePrefix(p_cmakePrefix)
{
  addDefaultOptions();
}

std::string Project::addPrefixTo(std::string_view p_varName) const
{
  const size_t retSize
      = p_varName.size() + 1
        + m_cmakePrefix.transform([](std::string_view p_cmakePrefix) -> size_t { return p_cmakePrefix.size(); }).value_or(size_t{});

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

void Project::addDefaultOptions()
{
  m_options.emplace(addPrefixTo("ENABLE_SANITIZERS"), "Generate compile_commands.json", OFF);
  m_options.emplace(addPrefixTo("BUILD_DOC"), "Build Doxygen documentation", OFF);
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
  p_file.writeSection("Compile options");
  p_file.writeln("");

  return {};
}

} // namespace symgen
