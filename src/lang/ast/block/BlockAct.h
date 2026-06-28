//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "Block.h"
#include "act/ActArg.h"
#include "cmd/BlockCmd.h"
#include "lang/TokenRef.h"
#include <string>
#include <vector>

namespace lang::ast::block {

  struct BlockAct : Block
  {
    std::string                    name;
    TokenRef                       nameToken;
    std::vector<act::ActArg>       args;
    std::unique_ptr<expr::Expr>    resultTypeExpr{};
    std::unique_ptr<cmd::BlockCmd> bodyCmd{};

    nlohmann::json toJson() override;
  };

} // namespace lang::ast::block
