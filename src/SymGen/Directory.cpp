#include <SymGen/Directory.hpp>

#include <filesystem>
#include <print>
#include <utility>

#include <SymGen/File/File.hpp>
#include <SymGen/File/Indent.hpp>
#include <SymGen/ProjectOption.hpp>

namespace symgen
{

Directory::Directory(const std::filesystem::path& p_path) noexcept
    : m_path(p_path)
{
}

Directory::Directory(std::filesystem::path&& p_path) noexcept
    : m_path(std::move(p_path))
{
}

Directory::Directory(const std::filesystem::path& p_path, const ProjectOption& p_projectOption) noexcept
    : m_path(p_path)
    , m_projectOption(p_projectOption)
{
}

Directory::Directory(std::filesystem::path&& p_path, const ProjectOption& p_projectOption) noexcept
    : m_path(std::move(p_path))
    , m_projectOption(p_projectOption)
{
}

void Directory::addSubDirectory(Directory&& p_subdirectory) noexcept
{
  m_subdirectories.insert(std::move(p_subdirectory));
}

void Directory::addSubDirectory(const Directory& p_subdirectory) noexcept
{
  m_subdirectories.insert(p_subdirectory);
}

File Directory::writeToFile(File p_file, bool p_isRecursive) const
{
  if (!m_subdirectories.empty())
  {
    p_file.writeSection("Subdirectories");
    p_file.writeln("");
  }

  for (const Directory& subdirectory : m_subdirectories)
  {
    if (subdirectory.getProjectOption())
    {
      p_file.writeln("if({})", subdirectory.getProjectOption()->get().getName());
      {
        const Indent indent;
        p_file.writeln("add_subdirectory({})", subdirectory.getPath().filename().string());
      }
      p_file.writeln("endif()");
    }
    else
    {
      p_file.writeln("add_subdirectory({})", subdirectory.getPath().filename().string());
    }
    p_file.writeln("");
  }
  if (p_isRecursive)
  {
    for (const Directory& subdirectory : m_subdirectories)
    {
      std::println("[Info] Writing to CMakeLists.txt in subdirectory: {}", subdirectory.getPath().string());

      std::filesystem::create_directories(subdirectory.getPath());
      subdirectory.writeToFile(File(subdirectory.getPath() / "CMakeLists.txt"), true);
    }
  }

  return p_file;
}

} // namespace symgen
