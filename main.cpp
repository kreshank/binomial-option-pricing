#include <iostream>
#include <unordered_map>
#include <string>
#include <stdexcept>
#include "binom.hpp"
#include "dsl/lexer.hpp"

template<typename T>
void dispatch(int, char*[]);

template<typename T>
Scenario<T> construct_scenario(int, char*[]);

int main(int argc, char* argv[])
{
  using Fn = void(*)(int, char*[]);
  std::unordered_map<std::string, Fn> dispatch_table = {
    {"float", dispatch<float>},
    {"f", dispatch<float>},
    {"double", dispatch<double>},
    {"d", dispatch<double>}
  };
  
  if (argc < 2 || !dispatch_table.count(argv[1])) {
    std::cerr << "Usage: " << argv[0] << " f[loat]|d[ouble] OptionType N S0 K u d r [payout formula]" << std::endl;
    return 1;
  }
  
  dispatch_table[std::string(argv[1])](argc, argv);
  return 0;
}

template<typename T>
Scenario<T> create_scenario(int argc, char* argv[]) {
  Scenario<T> scenario;
  if (!OptionTypeBMap.contains(argv[2])) {
    throw std::invalid_argument("Invalid OptionType. Requires: Call|Put|EUCall|EUPut|Custom.");
  }
  scenario.type = OptionTypeBMap.at(argv[2]);
  scenario.periods = std::stoi(argv[3]);
  if (scenario.periods <= 0) {
    throw std::invalid_argument("Requires N > 0.");
  }
  scenario.initial = parse<T>(argv[4]);
  if (scenario.initial <= 0) {
    throw std::invalid_argument("Requires S_0 > 0.");
  }
  scenario.strike = parse<T>(argv[5]);
  if (scenario.initial <= 0) {
    throw std::invalid_argument("Requires K > 0.");
  }
  scenario.u = parse<T>(argv[6]);
  scenario.d = parse<T>(argv[7]);
  scenario.r = parse<T>(argv[8]);
  if (not(0 < scenario.d && scenario.d < (1 + scenario.r) && (1 + scenario.r) < scenario.u)) {
    throw std::invalid_argument("Requires 0 < d < 1 + r < u.");
  }
  scenario.pstr = (1 + scenario.r - scenario.d) / (scenario.u - scenario.d);
  scenario.qstr = 1 - scenario.pstr;
  scenario.discount = 1 / (1 + scenario.r);
  if (argc >=  10) {
    scenario.payout_formula = argv[9];
  }
  return scenario;
}

template<typename T>
void dispatch(int argc, char* argv[]) {
  Scenario<T> scenario;
  EvalEngine<T> f;
  try {
    scenario = create_scenario<T>(argc, argv);
    std::cout << scenario.to_string() << std::endl;
    if (OptionTypeBMap.at(scenario.type) == "Custom") {
      f = EvalEngine<T>(argv[9]); 
    }
    else {

    }
    BinomModel<T> model(scenario);
    model._set_eval(f);
    model.compute_model();
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "Invalid arguments. " << e.what() << "\n";
  }
  catch (const std::exception e) {
    std::cerr << "Unknown exception: " << e.what() << "\n";
  }
}
