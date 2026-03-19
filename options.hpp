#ifndef OPTIONS_H
#define OPTIONS_H

#include <sstream>
#include "utility.hpp"

enum class OptionType {
  Call,
  Put,
  EUCall,
  EUPut,
  Custom
};

static BiMap<OptionType, std::string> OptionTypeBMap = {
  {OptionType::Call, "Call"},
  {OptionType::Put, "Put"},
  {OptionType::EUCall, "EUCall"},
  {OptionType::EUPut, "EUPut"},
  {OptionType::Custom, "Custom"},
};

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

#endif
