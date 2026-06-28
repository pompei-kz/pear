//
// Created by pompei on 2026-06-27.
//

#include "BlockAct.h"

namespace lang::ast::block {
  nlohmann::json BlockAct::toJson()
  {
    nlohmann::json j;

    j["1 type"] = "BlockAct";
    j["2 name"] = name;

    std::vector<nlohmann::json> argArr{};

    for (act::ActArg &arg : args) {
      argArr.push_back(arg.toJson());
    }

    j["3 args"] = argArr;

    return j;
  }
} // namespace lang::ast::block
