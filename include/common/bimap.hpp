#ifndef BIMAP_H
#define BIMAP_H

#include <array>
#include <unordered_map>
#include <type_traits>
#include <utility>
#include <stdexcept>

template<typename A,
         typename B,
         size_t N>
class ConstexprBiMap {
public:
  constexpr ConstexprBiMap(std::array<std::pair<A, B>, N> const& pairs) : data{pairs} {}
    
  constexpr ConstexprBiMap(std::pair<A, B> const (&arr)[N]) : data{} {
    for (size_t i = 0; i < N; i++) {
      data[i] = arr[i];
    }
  }

  constexpr size_t size() const {
    return data.size();
  }

  constexpr A at(B const& key) const {
    for (auto const& [a, b] : data) {
      if (b == key) {
        return a;
      }
    }
    throw std::out_of_range("Key doesn't exist");
  }

  constexpr B at(A const& key) const {
    for (auto const& [a, b] : data) {
      if (a == key) {
        return b;
      }
    }
    throw std::out_of_range("Key doesn't exist");
  }

  constexpr bool contains(A const& key) const {
    for (auto const& [a, b] : data) {
      if (a == key) {
        return true;
      }
    }
    return false;
  }

  constexpr bool contains(B const& key) const {
    for (auto const& [a, b] : data) {
      if (b == key) {
        return true;
      }
    }
    return false;
  }

private:
  std::array<std::pair<A, B>, N> data;
};

template<typename A,
         typename B,
         typename AHash,
         typename AEqual,
         typename BHash,
         typename BEqual>
class RuntimeBiMap {
public:
  RuntimeBiMap() : backward(), forward() {}
  B at(A const& key) const {
    return forward[key];
  }

  A at(B const& key) const {
    return backward[key];
  }

  bool contains(A const& key) const {
    return forward.find(key) != forward.end();
  }

  bool contains(B const& key) const {
    return backward.find(key) != backward.end();
  }

  void put(A const& key, B const& val) {
    forward[key] = val;
    backward[val] = key;
  }

  void put(B const& key, A const& val) {
    backward[key] = val;
    forward[val] = key;
  }

private:
  std::unordered_map<A, B, AHash, AEqual> forward;
  std::unordered_map<B, A, BHash, BEqual> backward;
};

template<typename A,
         typename B,
         typename AHash = std::hash<A>,
         typename AEqual = std::equal_to<A>,
         typename BHash = std::hash<B>,
         typename BEqual = std::equal_to<B>>
class BiMap {
public:
  static_assert(!std::is_same_v<A, B>, "A and B must be different types.");
  using dynamic_t = RuntimeBiMap<A, B, AHash, AEqual, BHash, BEqual>;
  
  template <size_t N>
  using const_t = ConstexprBiMap<A, B, N>;

  /*
   * Returns constexpr-friendly initialized BiMap. 
   * Will automatically deduce template input size.
   * @param initializer list of `std::pair<A, B>`
   */
  template<size_t N>
  static constexpr auto make_const(std::pair<A, B> const (&arr)[N]) {
    return const_t{arr};
  }

  /*
   * Returns constexpr-friendly initialized BiMap
   * @param `std::array` of `std::pair<A, B>` 
   */
  template<size_t N>
  static constexpr auto make_const(std::array<std::pair<A, B>, N> const& arr) {
    return const_t{arr};
  }
private:
  template<typename T, typename = void>
  struct has_hash : std::false_type{};

  template<typename T>
  struct has_hash<T, std::void_t<decltype(std::hash<T>{}(std::declval<T>()))>> : std::true_type{};

  template<typename T, typename = void>
  struct has_equal : std::false_type{};

  template<typename T>
  struct has_equal<T, std::void_t<decltype(std::declval<T>() == std::declval<T>())>> : std::true_type{};

  static_assert(has_hash<A>::value, "A type must be hashable at runtime");
  static_assert(has_equal<A>::value, "A type must be comparable at runtime");
  static_assert(has_hash<B>::value, "B type must be hashable at runtime");
  static_assert(has_equal<B>::value, "B type must be comparable at runtime");
};
#endif
