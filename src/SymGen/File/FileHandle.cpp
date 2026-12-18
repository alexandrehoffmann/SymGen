#include <SymGen/File/FileHandle.hpp>

#include <algorithm>
#include <cstdio>
#include <stdexcept>

// NOLINTBEGIN(cppcoreguidelines-owning-memory) : point of the class

namespace symgen
{

void FileHandleDeleter::operator()(FILE* p_fileHandle) const
{
  if (not std::ranges::contains(DO_NOT_DELETE, p_fileHandle))
  {
    if (std::fclose(p_fileHandle) != 0)
    {
      throw std::runtime_error("Failed to close file handle");
    }
  }
}

} // namespace symgen

// NOLINTEND(cppcoreguidelines-owning-memory)
