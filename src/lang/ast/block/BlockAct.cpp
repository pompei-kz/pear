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

    if (resultTypeExpr) {
      j["3 resultTypeExpr"] = resultTypeExpr->toJson();
    }

    std::vector<nlohmann::json> argArr{};

    for (act::ActArg &arg : args) {
      argArr.push_back(arg.toJson());
    }

    j["4 args"] = argArr;

    if (bodyCmd) {
      j["5 bodyCmd"] = bodyCmd->toJson();
    }

    return j;
  }
} // namespace lang::ast::block
