//
// Created by pompei on 2026-06-28.
//

#pragma once
#include "BlockCmd.h"

namespace lang::ast::block::cmd {

  struct BlockCmdList : BlockCmd
  {
    std::vector<std::unique_ptr<BlockCmd>> list{};

    BlockCmdList() = default;

    explicit BlockCmdList(std::vector<std::unique_ptr<BlockCmd>> &&list1)
        : list(std::move(list1))
    {}

    nlohmann::json toJson() override;
  };

} // namespace lang::ast::block::cmd
