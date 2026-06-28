//
// Created by pompei on 2026-06-27.
//

#include "FileAst.h"

#include "block/BlockUnit.h"
#include "lang/TokenConstants.h"
#include "lang/lexer/LexerAct.h"
#include "util/utils.h"

#include <iostream>

namespace lang::ast {
  void FileAst::generateAst()
  {
    const std::vector<TokenRef> tokenRefList = tokens_->oneLevelTokenRefList(0, 0);

    std::vector<std::vector<TokenRef>> tokenLines = split_NL_OpSemicolon(tokenRefList);

    for (std::vector<TokenRef> &tokenLine : tokenLines) {
      parseTopLevelTokenLine(tokenLine);
    }

    std::cout << "F2e3TmGg1s :: Hello World" << std::endl;
  }


  void FileAst::parseTopLevelTokenLine(const std::vector<TokenRef> &tokenLine)
  {
    if (tokenLine.empty()) return;

    const TokenRef                 &first     = tokenLine[0];
    const std::span<const TokenRef> tail      = std::span{tokenLine}.subspan(1);
    const TokenKind                 tokenKind = first.kind;

    if (tokenKind == TokenKind::LID) {
      const std::string txt = tokens_->extractTokenText(first);
      if (txt == UNIT) {
        parseTopLevelTokenLine_UNIT(first, tail);
        return;
      }
    }

    tokens_->diagnostics().push_back({
        .severity = DiagnosticMsgSeverity::ERROR,
        .code     = DiagnosticMsgCode::__TMP__,
        .msg      = "7lqzDJzYBV :: Не правильный токен первого уровня",
    });
  }

  void FileAst::parseTopLevelTokenLine_UNIT(const TokenRef &tokenUnit, const std::span<const TokenRef> &tail)
  {
    if (!tail.empty()) {
      tokens_->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "vO7JqO1S3v :: unit имеет дополнительные элементы",
      });
    }

    const std::vector<TokenRef>              tokenRefList = tokens_->oneLevelTokenRefChildren(&tokenUnit);
    const std::vector<std::vector<TokenRef>> tokenLines   = split_NL_OpSemicolon(tokenRefList);

    if (tokenLines.empty()) {
      throw std::runtime_error("ZepIadKTCh :: FATAL ERR");
    }

    const std::vector<TokenRef>                 &firstLine = tokenLines[0];
    const std::span<const std::vector<TokenRef>> bodyUnit  = std::span{tokenLines}.subspan(1);

    block::BlockUnit *blockUnit;

    {
      std::unique_ptr<block::BlockUnit> blockUnitPtr = std::make_unique<block::BlockUnit>();
      blockUnit                                      = blockUnitPtr.get();
      blocks_.push_back(std::move(blockUnitPtr));
    }

    // ReSharper disable once CppDFALocalValueEscapesScope
    blockUnit_fillFirstLine(blockUnit, firstLine);

    // ReSharper disable once CppDFALocalValueEscapesScope
    blockUnit_parseBody(blockUnit, bodyUnit);
  }

  void FileAst::blockUnit_fillFirstLine(block::BlockUnit *blockUnit, const std::vector<TokenRef> &firstLine) const
  {
    if (firstLine.empty()) {
      tokens_->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "cdp0ktpZdT :: У unit не указано имя",
      });
      return;
    }

    const TokenRef &firstToken = firstLine[0];

    if (firstLine.size() > 0) {
      tokens_->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "Kp2pVuZN5G :: У unit лишние токены",
      });
    }

    if (!firstToken.isID()) {
      tokens_->diagnostics().push_back({
          .severity = DiagnosticMsgSeverity::ERROR,
          .code     = DiagnosticMsgCode::__TMP__,
          .msg      = "qJg6hPLo4D :: У unit первый токен не правильный",
      });
      return;
    }

    blockUnit->name    = tokens_->extractTokenText(firstToken);
    blockUnit->nameRef = firstToken;
  }

  void FileAst::blockUnit_parseBody(block::BlockUnit *blockUnit, std::span<const std::vector<TokenRef>> bodyLines)
  {
    for (const std::vector<TokenRef> &bodyTokenLine : bodyLines) {

      if (bodyTokenLine.empty()) continue;

      const TokenRef                 &tokenFirst = bodyTokenLine[0];
      const std::span<const TokenRef> tail       = std::span{bodyTokenLine}.subspan(1);

      if (tokenFirst.kind == TokenKind::LID) {
        std::string txt = tokens_->extractTokenText(tokenFirst);
        if (txt == ACT) {

          lexer::LexerAct lexerAct(this, blockUnit);

          lexerAct.parse(tokenFirst, tail);
          continue;
        }
      }

      {
        std::unordered_map<std::string, std::string> msg_params{};
        msg_params.insert_or_assign("TOKEN", tokens_->extractTokenText(tokenFirst));

        tokens_->diagnostics().push_back({
            .severity   = DiagnosticMsgSeverity::ERROR,
            .code       = DiagnosticMsgCode::__TMP__,
            .msg        = "2DkzOaZxXa :: Не известный токен в unit {TOKEN}",
            .msg_params = msg_params,
        });
      }
    }
  }

  nlohmann::json FileAst::toJson()
  {
    nlohmann::json j;
    std::vector<nlohmann::json> blocks;

    for (const std::unique_ptr<block::Block> &block : blocks_) {
      blocks.push_back(block->toJson());
    }

    j["1 blocks"] = blocks;
    return j;
  }

} // namespace lang::ast
