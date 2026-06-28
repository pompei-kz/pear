//
// Created by pompei on 2026-06-28.
//

#include "LexerCmd.h"

#include "LexerText.h"
#include "lang/TokenConstants.h"
#include "lang/ast/block/cmd/BlockCmdNative.h"

namespace lang::lexer {

  std::unique_ptr<ast::block::cmd::BlockCmd> LexerCmd::parseTokenLine(const std::vector<TokenRef> &tokenLine)
  {
    if (tokenLine.empty()) {
      return nullptr;
    }

    bool needReturn = false;

    {
      std::unique_ptr<ast::block::cmd::BlockCmd> cmd = parseTokenLine__Native(needReturn, tokenLine);
      if (needReturn) return cmd;
    }
    {
      std::unique_ptr<ast::block::cmd::BlockCmd> cmd = parseTokenLine__Native(needReturn, tokenLine);
      if (needReturn) return cmd;
    }

    throw std::runtime_error("rscSnz1lRn :: Ещё не реализован нормально");
  }

  std::unique_ptr<ast::block::cmd::BlockCmd> LexerCmd::parseTokenLine__Native(bool &needReturn, const std::vector<TokenRef> &tokenLine)
  {
    const TokenRef &first = tokenLine[0];

    if (first.kind != TokenKind::ID) {
      return nullptr;
    }

    Tokens *tokens = fileAst_->tokens();

    {
      const std::string txt = tokens->extractTokenText(first);
      if (txt != NATIVE) {
        return nullptr;
      }
    }

    needReturn = true;

    if (tokenLine.size() == 1) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "4KbYsfNqLx :: Нативная команда без нативного текста",
      });
      return nullptr;
    }

    const TokenRef &second = tokenLine[1];

    if (!second.isTxt()) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "6p9a0bWF1X :: Не правильный тип второго токена",
      });
      return nullptr;
    }

    {
      const LexerText txt(fileAst_);
      auto result = std::make_unique<ast::block::cmd::BlockCmdNative>();
      result->nativeCode = txt.cutSpaces(second);
      return result;
    }
  }

} // namespace lang::lexer