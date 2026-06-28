//
// Created by pompei on 2026-06-28.
//

#include "BlockCmdList.h"

namespace lang::ast::block::cmd {

  nlohmann::json BlockCmdList::toJson()
  {
    nlohmann::json j;
    j["1 type"] = "BlockCmdList";

    std::vector<nlohmann::json> blocks;

    for (const std::unique_ptr<BlockCmd> &blockCmd : list) {
      blocks.push_back(blockCmd->toJson());
    }

    if (blocks.size() > 0) {
      j["2 list"] = blocks;
    }

    return j;
  }

} // namespace lang::ast::block::cmd
