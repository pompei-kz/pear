//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "Block.h"
#include "BlockAct.h"
#include "lang/TokenRef.h"

#include <memory>
#include <string>
#include <vector>

namespace lang::ast::block {

  struct BlockUnit : Block
  {
    std::string name{};
    TokenRef    nameRef{};

    std::vector<std::unique_ptr<BlockAct>> acts{};

    nlohmann::json toJson() override;
  };

} // namespace lang::ast::block
