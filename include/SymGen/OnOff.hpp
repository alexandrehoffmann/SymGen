#ifndef SYMGEN_ON_OFF_HPP
#define SYMGEN_ON_OFF_HPP

#include <cstdint>
namespace symgen
{

/**
 * @brief Represents the ON and OFF states as integer constants.
 */
enum : uint8_t // NOLINT(cppcoreguidelines-use-enum-class)
{
  ON = 1,
  OFF = 0
};

} // namespace symgen

#endif // SYMGEN_ON_OFF_HPP
