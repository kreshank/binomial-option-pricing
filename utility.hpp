#ifndef UTILITY_H
#define UTILITY_H

#include <map>
#include <type_traits>
#include <string>
#include <utility>
#include <initializer_list>

template<typename A, typename B>
class BiMap {
public:
  static_assert(!std::is_same_v<A,B>, "A and B must be different types.");

  BiMap(std::initializer_list<std::pair<A,B>> list) {
    for (auto ab : list) {
      A key = ab.first;
      B val = ab.second;
      forward[key] = val;
      backward[val] = key;
    }
  }

  B at(A key) const {
    return forward.at(key);
  }
  A at(B key) const {
    return backward.at(key);
  }
  bool contains(A key) const {
    return forward.find(key) != forward.end();
  }
  bool contains(B key) const {
    return backward.find(key) != backward.end();
  }
  void put(A key, B val) {
    forward[key] = val;
    backward[val] = key;
  }
  void put(B key, A val) {
    backward[key] = val;
    forward[val] = key;
  }
  A& operator[](const B& key) {
    return backward[key];
  }
  B& operator[](const A& key) {
    return forward[key];
  }
private:
  std::map<A,B> forward;
  std::map<B,A> backward;
};

template<typename T>
T parse(char* str) {
  if constexpr (std::is_same_v<T, float>) {
    return std::stof(str);
  }
  else if constexpr (std::is_same_v<T, double>) {
    return std::stod(str);
  }
  return 0;
}

#endif
