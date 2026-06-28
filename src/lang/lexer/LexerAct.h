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

    void parseDefinitionLine(ast::block::BlockAct *act, const std::vector<TokenRef> &firstLineTokens);
    void parseBodyLines(ast::block::BlockAct *act, const std::span<const std::vector<TokenRef>> &bodyLines);
    void parseDefinitionLine_beforeParenthesis(ast::block::BlockAct *act, const std::span<const TokenRef> &beforeArgArr) const;
    void parseDefinitionLine_parenthesis(ast::block::BlockAct *act, const std::vector<TokenRef> &argTokens) const;
    void parseDefinitionLine_parenthesis_beforeColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &beforeColon) const;
    void parseDefinitionLine_parenthesis_afterColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &afterColon) const;
    void parseDefinitionLine_afterParenthesis(ast::block::BlockAct *act, const std::span<const TokenRef> &afterParenthesis) const;
  };

} // namespace lang::lexer
