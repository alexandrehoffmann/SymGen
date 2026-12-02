#ifndef SYMGEN_INDENT_HPP
#define SYMGEN_INDENT_HPP

#include <cstdint>
namespace symgen
{

/**
 * @brief Manages indentation levels for formatted output.
 */
class Indent
{
public:
  /**
   * @brief Constructs an Indent object and increases the indentation level.
   */
  Indent() { ++s_indentLevel; }

  Indent(const Indent&) = delete;

  Indent(Indent&&) = delete;

  /**
   * @brief Destructs the Indent object and decreases the indentation level.
   */
  ~Indent() { --s_indentLevel; }

  Indent& operator=(const Indent&) = delete;

  Indent& operator=(Indent&&) = delete;

  /**
   * @brief Gets the current indentation level in spaces.
   * @return The number of spaces for the current indentation level.
   */
  static uint8_t getIndentation() { return s_indentLevel * SPACES_PER_LEVEL; }

private:
  inline static thread_local uint8_t s_indentLevel = 0;

  static constexpr uint8_t SPACES_PER_LEVEL = 2;
};

} // namespace symgen

#endif // SYMGEN_INDENT_HPP
