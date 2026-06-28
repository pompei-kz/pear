//
// Created by pompei on 2026-06-27.
//

#include "ActArg.h"

namespace lang::ast::block::act {
  nlohmann::json ActArg::toJson()
  {
    nlohmann::json j;

    j["1 name"] = name;

    if (typeExpr) {
      j["2 typeExpr"] = typeExpr->toJson();
    }

    return j;
  }
} // namespace lang::ast::block::act
