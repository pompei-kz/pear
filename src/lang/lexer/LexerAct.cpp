//
// Created by pompei on 2026-06-27.
//

#include "LexerAct.h"

#include "LexerCmd.h"
#include "LexerExpr.h"
#include "lang/ast/block/cmd/BlockCmd.h"
#include "lang/ast/block/cmd/BlockCmdList.h"
#include "util/utils.h"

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

    blockUnit_->acts.push_back(std::make_unique<ast::block::BlockAct>());
    ast::block::BlockAct *act = blockUnit_->acts.back().get();

    parseDefinitionLine(act, actFirstLine);
    parseBodyLines(act, actBodyLines);
  }

  void LexerAct::parseDefinitionLine(ast::block::BlockAct *act, const std::vector<TokenRef> &firstLineTokens)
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

    parseDefinitionLine_beforeParenthesis(act, beforeArgs.value());

    const std::vector<TokenRef> argTokens = tokens->oneLevelTokenRefChildren(parenthesis);

    parseDefinitionLine_parenthesis(act, argTokens);

    parseDefinitionLine_afterParenthesis(act, afterArgs.value());
  }

  void LexerAct::parseDefinitionLine_beforeParenthesis(ast::block::BlockAct *act, const std::span<const TokenRef> &beforeArgArr) const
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

  void LexerAct::parseDefinitionLine_parenthesis(ast::block::BlockAct *act, const std::vector<TokenRef> &argTokens) const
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

      parseDefinitionLine_parenthesis_beforeColon(&arg, beforeColon);
      parseDefinitionLine_parenthesis_afterColon(&arg, afterColon);
    }
  }

  void LexerAct::parseDefinitionLine_parenthesis_beforeColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &beforeColon) const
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

  void LexerAct::parseDefinitionLine_parenthesis_afterColon(ast::block::act::ActArg *arg, const std::vector<TokenRef> &afterColon) const
  {
    const LexerExpr lexerExpr(fileAst_);
    arg->typeExpr = std::move(lexerExpr.parse(afterColon));
  }

  void LexerAct::parseDefinitionLine_afterParenthesis(ast::block::BlockAct *act, const std::span<const TokenRef> &afterParenthesis) const
  {
    if (afterParenthesis.empty()) {
      fileAst_->tokens()->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "JeNDUXe3tk :: Не указан тип возвращаемого значения",
      });
      return;
    }

    const TokenRef &first = afterParenthesis[0];

    if (first.kind != TokenKind::OpArrowRight) {
      fileAst_->tokens()->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "rJlBy5B9Q4 :: Не верный токен в указании типа возвращаемого значения",
      });
      return;
    }

    const std::span<const TokenRef> tail = afterParenthesis.subspan(1);

    const LexerExpr lexerExpr(fileAst_);
    act->resultTypeExpr = std::move(lexerExpr.parse(tail));
  }

  void LexerAct::parseBodyLines(ast::block::BlockAct *act, const std::span<const std::vector<TokenRef>> &bodyLines)
  {
    std::vector<std::unique_ptr<ast::block::cmd::BlockCmd>> cmdList{};

    for (const std::vector<TokenRef> &tokenLine : bodyLines) {

      LexerCmd lexerCmd(fileAst_);

      // ReSharper disable once CppTooWideScope
      std::unique_ptr<ast::block::cmd::BlockCmd> cmdPtr = lexerCmd.parseTokenLine(tokenLine);

      if (cmdPtr) {
        cmdList.push_back(std::move(cmdPtr));
      }
    }

    if (cmdList.empty()) {
      return;
    }

    if (cmdList.size() == 1) {
      act->bodyCmd = std::move(cmdList.front());
      return;
    }

    act->bodyCmd = std::make_unique<ast::block::cmd::BlockCmdList>(std::move(cmdList));
  }

} // namespace lang::lexer
