#ifndef OPTIONS_H
#define OPTIONS_H

#include <sstream>
#include <string_view>
#include <common/conversion.hpp>
#include <common/bimap.hpp>

enum class OptionType {
  Call,
  Put,
  EUCall,
  EUPut,
  Custom
};


static constexpr auto OptionTypeBMap = BiMap<OptionType, std::string_view>::make_const({
  {OptionType::Call, "Call"},
  {OptionType::Put, "Put"},
  {OptionType::EUCall, "EUCall"},
  {OptionType::EUPut, "EUPut"},
  {OptionType::Custom, "Custom"},
});

template<typename T>
struct Scenario {
  OptionType type;
  int periods;
  T initial;
  T strike;
  T u;
  T d;
  T r;
  T pstr;
  T qstr;
  T discount;
  std::string payout_formula;
  std::string to_string() const {
    std::stringstream ss;
    ss << "{\n";
    ss << "\tType = " << OptionTypeBMap.at(type) << ",\n";
    ss << "\tN = " << periods << ",\n";
    ss << "\tS_0 = " << initial << ",\n";
    ss << "\tK = " << strike << ",\n";
    ss << "\tu = " << u << ",\n";
    ss << "\td = " << d << ",\n";
    ss << "\tr = " << r << ",\n";
    ss << "\tf = " << payout_formula << ",\n";
    ss << "}";
    return ss.str();
  };
};

template<typename T>
Scenario<T> parse_scenario(int argc, char* argv[]) {
  Scenario<T> scenario;
  if (!OptionTypeBMap.contains(argv[2])) {
    throw std::invalid_argument("Invalid OptionType. Requires: Call|Put|EUCall|EUPut|Custom.");
  }
  scenario.type = OptionTypeBMap.at(argv[2]);
  scenario.periods = std::stoi(argv[3]);
  if (scenario.periods <= 0) {
    throw std::invalid_argument("Requires N > 0.");
  }
  scenario.initial = cast_from_string<T>(argv[4]);
  if (scenario.initial <= 0) {
    throw std::invalid_argument("Requires S_0 > 0.");
  }
  scenario.strike = cast_from_string<T>(argv[5]);
  if (scenario.initial <= 0) {
    throw std::invalid_argument("Requires K > 0.");
  }
  scenario.u = cast_from_string<T>(argv[6]);
  scenario.d = cast_from_string<T>(argv[7]);
  scenario.r = cast_from_string<T>(argv[8]);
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

#endif
