//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "block/Block.h"
#include "block/BlockUnit.h"
#include "lang/Tokens.h"

#include <nlohmann/json.hpp>

namespace lang::ast {

  class FileAst
  {
    std::unique_ptr<Tokens> tokens_{};

    std::vector<std::unique_ptr<block::Block>> blocks_{};

  public:
    explicit FileAst(std::unique_ptr<Tokens> tokens)
        : tokens_(std::move(tokens))
    {}

    ~FileAst() = default;

    [[nodiscard]] Tokens *tokens() const { return tokens_.get(); }

    void generateAst();

    nlohmann::json toJson();

  private:
    void parseTopLevelTokenLine(const std::vector<TokenRef> &tokenLine);
    void parseTopLevelTokenLine_UNIT(const TokenRef &tokenUnit, const std::span<const TokenRef> &tail);
    void blockUnit_fillFirstLine(block::BlockUnit *blockUnit, const std::vector<TokenRef> &firstLine) const;
    void blockUnit_parseBody(block::BlockUnit *blockUnit, std::span<const std::vector<TokenRef>> bodyTokens);
  };

} // namespace lang::ast
