#include <cstdlib>

#include <SymGen/Project.hpp>

int main()
{
  symgen::Project project({ .name = "SymGen",
                            .version = "1.0.0",
                            .description = "A little CMakeLists.txt generator with python bindings.",
                            .languages = { symgen::Language::CXX } },
                          "SYMGEN");

  std::expected<void, symgen::Project::ProjectWriteError> res = project.writeToFile(symgen::File(symgen::FileHandle(stdout)));

  return res ? EXIT_SUCCESS : EXIT_FAILURE;
}
