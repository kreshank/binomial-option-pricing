#ifndef BINOM_H
#define BINOM_H

#include <dsl/engine.hpp>
#include <common/options.hpp>
#include <iostream>

template<typename T>
class _IBModel {
public:
  virtual ~_IBModel() = default;
  void _set_eval(EvalEngine<T> f) {
    this->f = std::move(f);
  }
  virtual void compute_model() = 0;
  _IBModel() = default;
protected:
  EvalEngine<T> f;
};

template<typename T>
class _BinomModelPathIndependent : public _IBModel<T> {
public:
  _BinomModelPathIndependent(const Scenario<T>& scenario) {
    this->scenario = scenario;
  }

  void compute_model() {
    compute_stock_price();

    _print_debug(S, "S"); 

    compute_option_price();

    _print_debug(V, "V");

    compute_stock_position();

    _print_debug(delta, "Δ");
  }
//private:
  Scenario<T> scenario;
  EvalEngine<T> f;

  std::vector<std::vector<T>> S;
  std::vector<std::vector<T>> V;
  std::vector<std::vector<T>> delta;
  std::vector<std::vector<std::string>> name;
  std::vector<std::vector<int>> num_paths;

  void _print_debug(std::vector<std::vector<T>> vec, std::string prefix) {
    for (size_t time = 0; time < vec.size(); time++) {
      for (size_t node_id = 0; node_id <= time; node_id++) {
        std::cout << prefix << "_" << time << "(" << name[time][node_id] << ") = " << vec[time][node_id] << std::endl;
      }
    }
  }
  
  void compute_stock_price() {
    S.resize(scenario.periods + 1, std::vector<T>());
    name.resize(scenario.periods + 1, std::vector<std::string>());
    num_paths.resize(scenario.periods + 1, std::vector<int>());
    std::vector<std::vector<std::pair<int,int>>> flips(scenario.periods + 1);
    S[0].push_back(scenario.initial);
    name[0].push_back("Ø");
    num_paths[0].push_back(1);
    flips[0].push_back({ 0, 0 });

    for (size_t time = 0; time < scenario.periods; time++) {
      S[time + 1].resize(time + 2);
      num_paths[time + 1].resize(time + 2);
      flips[time + 1].resize(time + 2);

      S[time + 1][0] = S[time][0] * scenario.u;
      num_paths[time + 1][0] = 1;
      num_paths[time + 1][time + 1] = 1;
      flips[time + 1][0] = { flips[time][0].first + 1, flips[time][0].second };

      for (size_t node_id = 0; node_id <= time; node_id++) {
        S[time + 1][node_id + 1] = S[time][node_id] * scenario.d;
        if (node_id != 0 && node_id != time) {
          num_paths[time + 1][node_id + 1] = num_paths[time][node_id] + num_paths[time][node_id + 1];
        }
        flips[time + 1][node_id + 1] = { 
          flips[time][node_id].first, flips[time][node_id].second + 1 
        };
      }
    }
    
    for (size_t time = 1; time <= scenario.periods; time++) {
      name[time].resize(time + 1);
      for (size_t node_id = 0; node_id <= time; node_id++) {
        auto name_gen = [](std::pair<int,int> HT){ 
          return std::string(HT.first, 'H') + std::string(HT.second, 'T');
        };
        name[time][node_id] = name_gen(flips[time][node_id]);
      }
    }
  }

  void compute_option_price() {
    V.resize(scenario.periods + 1, std::vector<T>());
    V[scenario.periods] = f.payouts(S, scenario.strike);

    for (size_t time = scenario.periods; time > 0; time--) {
      V[time - 1].resize(time);
      for (size_t node_id = 0; node_id < time; node_id++) {
        auto discount = [this](T a, T b) {
          return scenario.discount * (scenario.pstr * a + scenario.qstr * b);
        };
        V[time - 1][node_id] = discount(V[time][node_id], V[time][node_id + 1]);
      }
    }
  }

  void compute_stock_position() {
    delta.resize(scenario.periods, std::vector<T>());

    for (size_t time = scenario.periods; time > 0; time--) {
      delta[time - 1].resize(time);
      for (size_t node_id = 0; node_id < time; node_id++) {
        auto position = [](T VH, T VT, T SH, T ST) {
          return (VH - VT) / (SH - ST);
        };
        delta[time - 1][node_id] = position(
          V[time][node_id],
          V[time][node_id + 1],
          S[time][node_id],
          S[time][node_id + 1]
        );
      }
    }
  }
};

template<typename T>
class _BinomModelPathDependent : public _IBModel<T> {
public:
  _BinomModelPathDependent(const Scenario<T>& scenario) {
    
  }
  void compute_model() { }
private:

};

template<typename T>
class BinomModel {
public:
  BinomModel(const Scenario<T>& scenario) {
    this->scenario = scenario;
    bool path_independent = scenario.type == OptionType::EUCall || scenario.type == OptionType::EUPut;
    if (path_independent) {
      model = std::make_unique<_BinomModelPathIndependent<T>>(scenario);
    }
    else {
      model = std::make_unique<_BinomModelPathDependent<T>>(scenario);
    }
  }
  void _set_eval(EvalEngine<T> f) {
    this->f = std::move(f);
    model->_set_eval(std::move(f));
  }
  void compute_model() {
    model->compute_model();
  }
private:
  Scenario<T> scenario;
  std::unique_ptr<_IBModel<T>> model;
  EvalEngine<T> f;
};

#endif
