//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "Block.h"
#include "act/ActArg.h"
#include "lang/TokenRef.h"

#include <string>
#include <vector>

namespace lang::ast::block {

  struct BlockAct : Block
  {
    std::string name;
    TokenRef    nameToken;

    std::vector<act::ActArg> args;

    nlohmann::json toJson() override;
  };

} // namespace lang::ast::block
