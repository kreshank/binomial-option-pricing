#ifndef CONVERSION_H
#define CONVERSION_H

#include <type_traits>
#include <string>

template<typename T>
T cast_from_string(char* str) {
  if constexpr (std::is_same_v<T, float>) {
    return std::stof(str);
  }
  else if constexpr (std::is_same_v<T, double>) {
    return std::stod(str);
  }
  return 0;
}

#endif
