#include <cstdlib>
#include <expected>
#include <ranges>
#include <string>
#include <vector>

#include <SymGen/Compiler.hpp>
#include <SymGen/CompilerFlags.hpp>
#include <SymGen/File/File.hpp>
#include <SymGen/File/FileHandle.hpp>
#include <SymGen/Language.hpp>
#include <SymGen/Project.hpp>

int main()
{
  symgen::Project project({ .name = "SymGen",
                            .version = "1.0.0",
                            .description = "A little CMakeLists.txt generator with python bindings.",
                            .languages = { symgen::Language::CXX } },
                          "SYMGEN");

  project.addCompileOptions(symgen::Compiler::GCC, std::ranges::to<std::vector<std::string>>(symgen::gcc::STRICT_COMPILE_FLAGS));
  project.addCompileOptions(symgen::Compiler::CLANG, std::ranges::to<std::vector<std::string>>(symgen::clang::STRICT_COMPILE_FLAGS));
  project.addCompileOptions(symgen::Compiler::MSVC, std::ranges::to<std::vector<std::string>>(symgen::msvc::STRICT_COMPILE_FLAGS));

  const std::expected<void, symgen::Project::ProjectWriteError> res = project.writeToFile(symgen::File(symgen::FileHandle(stdout)));

  return res ? EXIT_SUCCESS : EXIT_FAILURE;
}
