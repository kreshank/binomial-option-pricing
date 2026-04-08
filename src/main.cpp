#include <iostream>
#include <unordered_map>
#include <string>
#include <stdexcept>
#include <binom.hpp>
#include <dsl/engine.hpp>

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
void dispatch(int argc, char* argv[]) {
  Scenario<T> scenario;
  EvalEngine<T> f;
  try {
    scenario = parse_scenario<T>(argc, argv);
    std::cout << scenario.to_string() << std::endl;
    if (OptionTypeBMap.at(scenario.type) == "Custom") {
      f = EvalEngine<T>(argv[9]); 
    }
    else {

    }
    BinomModel<T> model(scenario);
    model._set_eval(std::move(f));
    model.compute_model();
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "Invalid arguments. " << e.what() << "\n";
  }
  catch (const std::exception& e) {
    std::cerr << "Unknown exception: " << e.what() << "\n";
  }
}
