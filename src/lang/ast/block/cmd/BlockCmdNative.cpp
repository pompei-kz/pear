//
// Created by pompei on 2026-06-28.
//

#include "BlockCmdNative.h"

namespace lang::ast::block::cmd {

  nlohmann::json BlockCmdNative::toJson()
  {
    nlohmann::json j;
    j["1 type"]       = "BlockCmdNative";
    j["2 nativeCode"] = nativeCode;
    return j;
  }

} // namespace lang::ast::block::cmd
