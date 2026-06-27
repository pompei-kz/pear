//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "lang/ast/FileAst.h"

namespace lang::lexer {

  class LexerAct
  {
    ast::FileAst          *fileAst_;
    ast::block::BlockUnit *blockUnit_;

  public:
    LexerAct(ast::FileAst *fileAst, ast::block::BlockUnit *blockUnit)
        : fileAst_(fileAst)
        , blockUnit_(blockUnit)
    {}

    void parse(const TokenRef &tokenFirst, const std::span<const TokenRef> lineTail);
    void parseFirstLine(const std::vector<TokenRef> &firstLineTokens);
    void parseBodyLines(const std::span<const std::vector<TokenRef>> &bodyLines);
    void parse_beforeArgArr(ast::block::BlockAct *act, const std::span<const TokenRef> &beforeArgArr) const;
    void parse_argTokens(ast::block::BlockAct *act, const std::vector<TokenRef> &argTokens);
    void parseArg_beforeColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &beforeColon) const;
    void parseArg_afterColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &afterColon) const;
  };

} // namespace lang::lexer
