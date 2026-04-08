#ifndef CONVERSION_H
#define CONVERSION_H

#include <type_traits>
#include <string>
#include <memory>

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

/*
 * Cast `std::unique_ptr` while preserving ownership
 * @param base pointer to be cast
 * @returns `std::unique_ptr<Derived>` if possible, `nullptr` otherwise.
 */
template<typename Derived, typename Base>
std::unique_ptr<Derived> unique_ptr_cast(std::unique_ptr<Base>&& base) {
  if (auto* ptr = dynamic_cast<Derived*>(base.get())) {
    base.release();
    return std::unique_ptr<Derived>(ptr);
  }
  return nullptr;
}

#endif
