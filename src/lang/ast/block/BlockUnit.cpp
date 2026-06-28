//
// Created by pompei on 2026-06-27.
//

#include "BlockUnit.h"

namespace lang::ast::block {

  nlohmann::json BlockUnit::toJson()
  {
    nlohmann::json j;
    j["1 type"] = "BlockUnit";
    j["2 name"] = name;

    std::vector<nlohmann::json> actsJson{};

    for (std::unique_ptr<BlockAct> &blockAct : acts) {
      nlohmann::json jj = blockAct->toJson();
      actsJson.push_back(jj);
    }

    j["3 acts"] = actsJson;

    return j;
  }
} // namespace lang::ast::block