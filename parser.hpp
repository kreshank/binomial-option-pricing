#ifndef PARSER_H
#define PARSER_H

#include "options.hpp"
#include "ast.hpp"
#include <algorithm>
#include <vector>
#include <iostream>
#include <memory>

template<typename T>
class EvalEngine {
public:
  bool pind;
  EvalEngine() {}
  EvalEngine(std::string payout) {
    this->payout = payout;
    pind = true;
  }
  
  std::vector<T> payouts(std::vector<std::vector<T>> S, T K) {
    std::vector<T> payoffs;
    auto last = S.rbegin();
    for (const auto& s : *last) {
      payoffs.push_back(std::max(s - K, T{0}));
    }
    return payoffs;
  }
private:
  std::string payout;
  
  void create_generator() {
    
  }
};

#endif
