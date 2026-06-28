//
// Created by pompei on 2026-06-28.
//

#pragma once
#include "lang/ast/FileAst.h"

namespace lang::lexer {

  class LexerCmd
  {
    ast::FileAst *fileAst_;

  public:
    explicit LexerCmd(ast::FileAst *fileAst)
        : fileAst_(fileAst)
    {}

    std::unique_ptr<ast::block::cmd::BlockCmd> parseTokenLine(const std::vector<TokenRef> &tokenLine);

    std::unique_ptr<ast::block::cmd::BlockCmd> parseTokenLine__Native(bool &needReturn, const std::vector<TokenRef> &tokenLine);
  };

} // namespace lang::lexer
