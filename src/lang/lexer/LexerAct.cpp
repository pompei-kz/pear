//
// Created by pompei on 2026-06-27.
//

#include "LexerAct.h"

#include "LexerExpr.h"
#include "lang/ast/expr/ExprThisUnit.h"
#include "util/utils.h"

#include <iostream>

namespace lang::lexer {
  void LexerAct::parse(const TokenRef &tokenAct, const std::span<const TokenRef> lineTail)
  {
    Tokens *const tokens = fileAst_->tokens();

    if (!lineTail.empty()) {
      const TokenRef                              &first = lineTail[0];
      std::unordered_map<std::string, std::string> msg_params{};

      msg_params.insert_or_assign("TOKEN", tokens->extractTokenText(first));

      tokens->diagnostics().push_back({
          .severity   = DiagnosticMsgSeverity::ERROR,
          .code       = DiagnosticMsgCode::__TMP__,
          .msg        = "WfNj4SXgPN :: Не понятные токены после act_: {TOKEN}",
          .msg_params = msg_params,
      });
    }

    const std::vector<TokenRef>                  actTokenRefList = tokens->oneLevelTokenRefChildren(&tokenAct);
    const std::vector<std::vector<TokenRef>>     actTokenLines   = split_NL_OpSemicolon(actTokenRefList);
    const std::vector<TokenRef>                 &actFirstLine    = actTokenLines[0];
    const std::span<const std::vector<TokenRef>> actBodyLines    = std::span{actTokenLines}.subspan(1);

    parseFirstLine(actFirstLine);
    parseBodyLines(actBodyLines);
  }

  void LexerAct::parseFirstLine(const std::vector<TokenRef> &firstLineTokens)
  {
    std::optional<std::span<const TokenRef>> beforeArgs;
    const TokenRef                          *parenthesis = nullptr;
    std::optional<std::span<const TokenRef>> afterArgs;

    for (uint32_t i = 0; i < firstLineTokens.size(); ++i) {
      const TokenRef &token = firstLineTokens[i];
      if (token.kind == TokenKind::LParenthesis) {
        beforeArgs  = std::span(firstLineTokens).subspan(0, i);
        parenthesis = &token;
        afterArgs   = std::span(firstLineTokens).subspan(i + 1, firstLineTokens.size() - i - 1);
        break;
      }
    }

    Tokens *const tokens = fileAst_->tokens();

    if (parenthesis == nullptr) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "Sv3q38nrTS :: Нет круглых скобок в объявлении акта",
      });
      return;
    }

    blockUnit_->acts.push_back(std::make_unique<ast::block::BlockAct>());
    ast::block::BlockAct *act = blockUnit_->acts.back().get();

    parse_beforeArgArr(act, beforeArgs.value());

    std::vector<TokenRef> argTokens = tokens->oneLevelTokenRefChildren(parenthesis);

    parse_argTokens(act, argTokens);

    std::cout << "vU7cTeYuUp :: Before parenthesis" << std::endl;
    printTokenSpan(fileAst_->tokens(), beforeArgs.value());

    std::cout << std::endl;

    std::cout << "YhqAXbB5rM :: After parenthesis" << std::endl;
    printTokenSpan(fileAst_->tokens(), afterArgs.value());

    std::cout << std::endl;
  }

  void LexerAct::parse_beforeArgArr(ast::block::BlockAct *act, const std::span<const TokenRef> &beforeArgArr) const
  {
    Tokens *const tokens = fileAst_->tokens();

    if (beforeArgArr.empty()) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "4bY9VpVMde :: Не указано имя акта",
      });
    } else {
      const TokenRef &nameToken = beforeArgArr[0];

      if (!nameToken.isID()) {
        tokens->diagnostics().push_back({
            .severity = DiagnosticMsgSeverity::ERROR,
            .code     = DiagnosticMsgCode::__TMP__,
            .msg      = "9ZV461moK0 :: Не верный тип токена для имени акта",
        });
      } else {

        act->name      = tokens->extractTokenText(nameToken);
        act->nameToken = nameToken;
      }

      if (beforeArgArr.size() > 1) {
        tokens->diagnostics().push_back({
            .severity = DiagnosticMsgSeverity::ERROR,
            .code     = DiagnosticMsgCode::__TMP__,
            .msg      = "ITJu6uU9o4 :: Лишние токены после имени акта",
        });
      }
    }
  }

  void LexerAct::parseBodyLines(const std::span<const std::vector<TokenRef>> &bodyLines)
  {}

  void LexerAct::parse_argTokens(ast::block::BlockAct *act, const std::vector<TokenRef> &argTokens)
  {
    std::vector<std::vector<TokenRef>> argLines = split_OpComma(argTokens);

    Tokens *const tokens = fileAst_->tokens();

    for (std::vector<TokenRef> &argLine : argLines) {

      std::vector<TokenRef> beforeColon;
      TokenRef              colon{};
      std::vector<TokenRef> afterColon;

      colon.kind = TokenKind::NONE;

      splitFirst(
          argLine,
          [](const TokenRef &tokenRef) { //
            return tokenRef.kind == TokenKind::OpColon;
          },
          beforeColon,
          colon,
          afterColon);

      if (colon.kind == TokenKind::NONE) {
        tokens->diagnostics().push_back({
            .severity = DiagnosticMsgSeverity::ERROR,
            .code     = DiagnosticMsgCode::__TMP__,
            .msg      = "JcXUEf9LmQ :: У аргумента акта нету двоеточия",
        });
        continue;
      }

      act->args.push_back({});
      ast::block::act::ActArg &arg = act->args.back();

      arg.colonToken = colon;

      parseArg_beforeColon(&arg, beforeColon);
      parseArg_afterColon(&arg, afterColon);
    }
  }

  void LexerAct::parseArg_beforeColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &beforeColon) const
  {
    Tokens *tokens = fileAst_->tokens();

    if (beforeColon.empty()) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "Z4FZAFmPsn :: Не указано имя аргумента",
      });
      return;
    }

    if (beforeColon.size() > 1) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "GC3PWu5aKn :: Количество токенов для имени аргумента",
      });
    }

    const TokenRef &first = beforeColon[0];

    if (!first.isID()) {
      tokens->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "ck0iwSGzXZ :: Не правильный токен для имени аргумента",
      });
      return;
    }

    arg->name      = tokens->extractTokenText(first);
    arg->nameToken = first;
  }

  void LexerAct::parseArg_afterColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &afterColon) const
  {
    LexerExpr lexerExpr(fileAst_);
    arg->expr = std::move(lexerExpr.parse(afterColon));
  }
} // namespace lang::lexer
