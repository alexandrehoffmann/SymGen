#ifndef SYMGEN_FILE_HANDLE_HPP
#define SYMGEN_FILE_HANDLE_HPP

#include <array>
#include <cstdio>
#include <memory>

namespace symgen
{

/**
 * @brief Deleter for FileHandle that closes the file unless it is stdout or stderr.
 */
struct FileHandleDeleter
{
  /**
   * @brief Array of file handles that should not be deleted.
   */
  static inline const std::array DO_NOT_DELETE = { stdout, stderr, stdin };

  /**
   * @brief Closes the file handle if it is not in the DO_NOT_DELETE array.
   * @param p_fileHandle The file handle to close.
   */
  void operator()(FILE* p_fileHandle) const;
};

/**
 * @brief Unique pointer type for managing FILE handles with FileHandleDeleter.
 */
using FileHandle = std::unique_ptr<FILE, FileHandleDeleter>;

} // namespace symgen

#endif // SYMGEN_FILE_HANDLE_HPP
