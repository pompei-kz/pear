//
// Created by pompei on 2026-06-28.
//

#pragma once
#include "BlockCmd.h"

namespace lang::ast::block::cmd {

  struct BlockCmdNative : BlockCmd
  {
    std::string nativeCode;

    nlohmann::json toJson() override;
  };

} // namespace lang::ast::block::cmd
