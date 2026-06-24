//
// Created by pompei on 2026-06-24.
//

#include <lang/TokenConstants.h>
#include <lang/Tokens.h>

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace {

  using lang::DiagnosticMsgCode;
  using lang::TokenKind;
  using lang::Tokens;

  struct Tok
  {
    TokenKind   kind;
    std::string text;
    uint32_t    positionToken;
    uint32_t    positionClose;
  };

  // Прогоняет токенайзер и собирает все токены в линейный список (через positionNext).
  std::vector<Tok> lex(Tokens &tokens)
  {
    tokens.tokenize();
    std::vector<Tok> result;
    if (tokens.tokenBytes().empty()) {
      return result;
    }
    uint32_t pos = 0;
    while (true) {
      const auto ref = tokens.tokenByPosition(pos);
      result.push_back({ref.kind, tokens.extractTokenText(ref), ref.positionToken, ref.positionClose});
      if (ref.positionNext == 0) {
        break;
      }
      pos = ref.positionNext;
    }
    return result;
  }

  std::vector<Tok> lex(const std::string &src)
  {
    Tokens tokens = Tokens::fromString(src);
    return lex(tokens);
  }

  std::vector<TokenKind> kinds(const std::vector<Tok> &tokVec)
  {
    std::vector<TokenKind> k;
    for (const Tok &t : tokVec) {
      k.push_back(t.kind);
    }
    return k;
  }

  bool hasDiag(const Tokens &tokens, const DiagnosticMsgCode code)
  {
    for (const lang::DiagnosticMsg &d : tokens.diagnostics()) {
      if (d.code == code) {
        return true;
      }
    }
    return false;
  }

} // namespace

TEST(Tokens, Empty)
{
  const std::vector<Tok> tokVec = lex("");
  EXPECT_TRUE(tokVec.empty());
}

TEST(Tokens, SingleIdentifier)
{
  const std::vector<Tok> tokVec = lex("hello");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "hello");
}

TEST(Tokens, IdentifierWithDigitsAndUnderscore)
{
  const std::vector<Tok> tokVec = lex("foo_bar123");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "foo_bar123");
}

TEST(Tokens, WhitespaceSeparatesTokens)
{
  const std::vector<Tok> tokVec = lex("a  b\tc");
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].text, "a");
  EXPECT_EQ(tokVec[1].text, "b");
  EXPECT_EQ(tokVec[2].text, "c");
}

TEST(Tokens, Newline)
{
  const std::vector<Tok> tokVec = lex("a\nb");
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[1].kind, TokenKind::NL);
  EXPECT_EQ(tokVec[1].text, "\n");
  EXPECT_EQ(tokVec[2].kind, TokenKind::ID);
}

TEST(Tokens, Numbers)
{
  const std::vector<Tok> tokVec = lex("12 345");
  ASSERT_EQ(tokVec.size(), 2u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::Number);
  EXPECT_EQ(tokVec[0].text, "12");
  EXPECT_EQ(tokVec[1].kind, TokenKind::Number);
  EXPECT_EQ(tokVec[1].text, "345");
}

TEST(Tokens, NumberWithExponent)
{
  const std::vector<Tok> tokVec = lex("3E+5 7e-2 9e10");
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::Number);
  EXPECT_EQ(tokVec[0].text, "3E+5");
  EXPECT_EQ(tokVec[1].text, "7e-2");
  EXPECT_EQ(tokVec[2].text, "9e10");
}

TEST(Tokens, OperatorsGreedySpaceShip)
{
  const std::vector<Tok> tokVec = lex("<=>");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::OpSpaceShip);
  EXPECT_EQ(tokVec[0].text, "<=>");
}

TEST(Tokens, OperatorsGreedyDots)
{
  const std::vector<Tok> tokVec = lex("....");
  ASSERT_EQ(tokVec.size(), 2u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::OpDot3);
  EXPECT_EQ(tokVec[0].text, "...");
  EXPECT_EQ(tokVec[1].kind, TokenKind::OpDot);
  EXPECT_EQ(tokVec[1].text, ".");
}

TEST(Tokens, OperatorsSymbolic)
{
  const std::vector<Tok>       tokVec   = lex("++ -- == != <= >= := <> < > + - * / = : ; , .");
  const std::vector<TokenKind> expected = {
      TokenKind::OpPlusPlus,    TokenKind::OpMinusMinus, TokenKind::OpEqEq,    TokenKind::OpNotEq,  TokenKind::OpLessOrEq,
      TokenKind::OpGreaterOrEq, TokenKind::OpColonEq,    TokenKind::OpDiamond, TokenKind::OpLess,   TokenKind::OpGreater,
      TokenKind::OpPlus,        TokenKind::OpMinus,      TokenKind::OpMul,     TokenKind::OpDivide, TokenKind::OpEq,
      TokenKind::OpColon,       TokenKind::OpSemicolon,  TokenKind::OpComma,   TokenKind::OpDot,
  };
  EXPECT_EQ(kinds(tokVec), expected);
}

TEST(Tokens, OperatorsAlphabetic)
{
  const std::vector<Tok>       tokVec   = lex("a AND b OR NOT c XOR d");
  const std::vector<TokenKind> expected = {
      TokenKind::ID,
      TokenKind::OpAnd,
      TokenKind::ID,
      TokenKind::OpOr,
      TokenKind::OpNot,
      TokenKind::ID,
      TokenKind::OpXor,
      TokenKind::ID,
  };
  EXPECT_EQ(kinds(tokVec), expected);
}

TEST(Tokens, AllOperatorTextsAreInOperatorsMap)
{
  // Все виды токенов, начинающиеся с Op, должны быть перечислены в OPERATORS.
  for (int i = static_cast<int>(TokenKind::OpPlus); i <= static_cast<int>(TokenKind::OpDot3); ++i) {
    const auto kind = static_cast<TokenKind>(i);
    EXPECT_TRUE(lang::OPERATORS_REVERSE.contains(kind)) << "operator kind " << i << " missing from OPERATORS";
  }
}

TEST(Tokens, Parentheses)
{
  const std::vector<Tok> tokVec = lex("(a)");
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LParenthesis);
  EXPECT_EQ(tokVec[1].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[2].kind, TokenKind::RParenthesis);
  // PositionClose открывающей скобки указывает на токен закрывающей
  EXPECT_EQ(tokVec[0].positionClose, tokVec[2].positionToken);
}

TEST(Tokens, NestedBraces)
{
  const std::vector<Tok> tokVec = lex("{ ( ) }");
  ASSERT_EQ(tokVec.size(), 4u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LBrace);
  EXPECT_EQ(tokVec[1].kind, TokenKind::LParenthesis);
  EXPECT_EQ(tokVec[2].kind, TokenKind::RParenthesis);
  EXPECT_EQ(tokVec[3].kind, TokenKind::RBrace);
  EXPECT_EQ(tokVec[1].positionClose, tokVec[2].positionToken);
  EXPECT_EQ(tokVec[0].positionClose, tokVec[3].positionToken);
}

TEST(Tokens, OpenCloseIdentifiers)
{
  auto                   tokens = Tokens::fromString("if x if_");
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LID);
  EXPECT_EQ(tokVec[0].text, "if");
  EXPECT_EQ(tokVec[1].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[2].kind, TokenKind::RID);
  EXPECT_EQ(tokVec[2].text, "if_");
  EXPECT_EQ(tokVec[0].positionClose, tokVec[2].positionToken);
  EXPECT_TRUE(tokens.diagnostics().empty());
}

TEST(Tokens, OpenCloseUnitAndMethod)
{
  auto                   tokens = Tokens::fromString("unit method method_ unit_");
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 4u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LID);
  EXPECT_EQ(tokVec[1].kind, TokenKind::LID);
  EXPECT_EQ(tokVec[2].kind, TokenKind::RID);
  EXPECT_EQ(tokVec[3].kind, TokenKind::RID);
  EXPECT_EQ(tokVec[1].positionClose, tokVec[2].positionToken); // method <-> method_
  EXPECT_EQ(tokVec[0].positionClose, tokVec[3].positionToken); // unit <-> unit_
  EXPECT_TRUE(tokens.diagnostics().empty());
}

TEST(Tokens, MismatchedPairParenClosedByIf)
{
  // `if ( if_` - скобка закрыта ифом: нужно закрыть иф и закрыть скобку, и кинуть ошибку.
  auto                   tokens = Tokens::fromString("if ( if_");
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LID);          // if
  EXPECT_EQ(tokVec[1].kind, TokenKind::LParenthesis); // (
  EXPECT_EQ(tokVec[2].kind, TokenKind::RID);          // if_

  // и иф, и скобка закрыты токеном if_
  EXPECT_EQ(tokVec[0].positionClose, tokVec[2].positionToken);
  EXPECT_EQ(tokVec[1].positionClose, tokVec[2].positionToken);

  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::MISMATCHED_PAIR));

  // Сообщение должно содержать три места: где открыта скобка, где открыт иф, где закрыта неправильно.
  bool found = false;
  for (const auto &d : tokens.diagnostics()) {
    if (d.code == DiagnosticMsgCode::MISMATCHED_PAIR) {
      EXPECT_EQ(d.lines.size(), 3u);
      found = true;
    }
  }
  EXPECT_TRUE(found);
}

TEST(Tokens, UnmatchedCloser)
{
  auto tokens = Tokens::fromString(")");
  lex(tokens);
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNMATCHED_CLOSER));
}

TEST(Tokens, UnclosedOpener)
{
  auto                   tokens = Tokens::fromString("(");
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::LParenthesis);
  EXPECT_EQ(tokVec[0].positionClose, 0u); // так и не закрыт
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNCLOSED_TOKEN));
}

TEST(Tokens, UnclosedOpenId)
{
  auto tokens = Tokens::fromString("if x");
  lex(tokens);
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNCLOSED_TOKEN));
}

TEST(Tokens, SingleLineComment)
{
  const std::vector<Tok> tokVec = lex("a \\\\ comment here\nb");
  ASSERT_EQ(tokVec.size(), 4u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[1].kind, TokenKind::CommentOne);
  EXPECT_EQ(tokVec[1].text, "\\\\ comment here");
  EXPECT_EQ(tokVec[2].kind, TokenKind::NL);
  EXPECT_EQ(tokVec[3].kind, TokenKind::ID);
}

TEST(Tokens, MultiLineComment)
{
  const std::vector<Tok> tokVec = lex("a \\* multi\nline *\\ b");
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[1].kind, TokenKind::CommentMul);
  EXPECT_EQ(tokVec[1].text, "\\* multi\nline *\\");
  EXPECT_EQ(tokVec[2].kind, TokenKind::ID);
}

TEST(Tokens, UnterminatedMultiLineComment)
{
  auto                   tokens = Tokens::fromString("\\* never closed");
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::CommentMul);
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNTERMINATED_COMMENT));
}

TEST(Tokens, TextWhole)
{
  const std::vector<Tok> tokVec = lex("[hello world]");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::Txt);
  EXPECT_EQ(tokVec[0].text, "[hello world]");
}

TEST(Tokens, TextWithSingleSubstitution)
{
  // [t1 { expr } t2]
  const std::vector<Tok>       tokVec   = lex("[t1 { x } t2]");
  const std::vector<TokenKind> expected = {
      TokenKind::TxtOpen,
      TokenKind::ID,
      TokenKind::TxtClose,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[0].text, "[t1 {");
  EXPECT_EQ(tokVec[1].text, "x");
  EXPECT_EQ(tokVec[2].text, "} t2]");
  EXPECT_EQ(tokVec[0].positionClose, tokVec[2].positionToken);
}

TEST(Tokens, TextWithMultipleSubstitutions)
{
  // [t1 { v1 } t2 { v2 } t3]
  const std::vector<Tok>       tokVec   = lex("[t1 { v1 } t2 { v2 } t3]");
  const std::vector<TokenKind> expected = {
      TokenKind::TxtOpen,
      TokenKind::ID,
      TokenKind::TxtInner,
      TokenKind::ID,
      TokenKind::TxtClose,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[0].text, "[t1 {");
  EXPECT_EQ(tokVec[2].text, "} t2 {");
  EXPECT_EQ(tokVec[4].text, "} t3]");
  EXPECT_EQ(tokVec[0].positionClose, tokVec[4].positionToken);
}

TEST(Tokens, TextWithBraceInsideExpression)
{
  // Внутри выражения текстовой константы фигурные скобки - обычные LBrace/RBrace.
  const std::vector<Tok>       tokVec   = lex("[a{ {b} }c]");
  const std::vector<TokenKind> expected = {
      TokenKind::TxtOpen,
      TokenKind::LBrace,
      TokenKind::ID,
      TokenKind::RBrace,
      TokenKind::TxtClose,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[1].positionClose, tokVec[3].positionToken); // { <-> }
  EXPECT_EQ(tokVec[0].positionClose, tokVec[4].positionToken); // TxtOpen <-> TxtClose
}

TEST(Tokens, NestedTextConstants)
{
  const std::vector<Tok>       tokVec   = lex("[a{ [b] }c]");
  const std::vector<TokenKind> expected = {
      TokenKind::TxtOpen,
      TokenKind::Txt,
      TokenKind::TxtClose,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[1].text, "[b]");
}

TEST(Tokens, UnterminatedText)
{
  auto tokens = Tokens::fromString("[no close");
  lex(tokens);
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNTERMINATED_TEXT));
}

TEST(Tokens, LongIdentifierUses16Bit)
{
  const std::string      longId(300, 'a');
  const std::vector<Tok> tokVec = lex(longId);
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID16);
  EXPECT_EQ(tokVec[0].text, longId);
}

TEST(Tokens, ShortIdentifierUses8Bit)
{
  const std::string      id(255, 'a');
  const std::vector<Tok> tokVec = lex(id);
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, id);
}

TEST(Tokens, ExtractTokenTextMatchesPositions)
{
  const std::string      src    = "alpha + 42";
  auto                   tokens = Tokens::fromString(src);
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 3u);
  EXPECT_EQ(tokVec[0].text, "alpha");
  EXPECT_EQ(tokVec[1].text, "+");
  EXPECT_EQ(tokVec[2].text, "42");
}

TEST(Tokens, UnexpectedCharacter)
{
  auto tokens = Tokens::fromString("@");
  lex(tokens);
  EXPECT_TRUE(hasDiag(tokens, DiagnosticMsgCode::UNEXPECTED_CHAR));
}

TEST(Tokens, MixedRealisticSnippet)
{
  auto                         tokens   = Tokens::fromString("if ( a := 1 ) if_");
  const std::vector<Tok>       tokVec   = lex(tokens);
  const std::vector<TokenKind> expected = {
      TokenKind::LID,
      TokenKind::LParenthesis,
      TokenKind::ID,
      TokenKind::OpColonEq,
      TokenKind::Number,
      TokenKind::RParenthesis,
      TokenKind::RID,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_TRUE(tokens.diagnostics().empty());
  EXPECT_EQ(tokVec[1].positionClose, tokVec[5].positionToken); // ( <-> )
  EXPECT_EQ(tokVec[0].positionClose, tokVec[6].positionToken); // if <-> if_
}

TEST(Tokens, LineColByPosition)
{
  //                       0 1 2  3 4 5  6 7
  const std::string src    = "ab\ncd\nef";
  auto              tokens = Tokens::fromString(src);
  tokens.tokenize(); // заполняет lines_

  // строка 1
  EXPECT_EQ(tokens.lineColByPosition(0).line, 1u);
  EXPECT_EQ(tokens.lineColByPosition(0).column, 1u);
  EXPECT_EQ(tokens.lineColByPosition(1).line, 1u);
  EXPECT_EQ(tokens.lineColByPosition(1).column, 2u);
  // строка 2 (после '\n' на позиции 2)
  EXPECT_EQ(tokens.lineColByPosition(3).line, 2u);
  EXPECT_EQ(tokens.lineColByPosition(3).column, 1u);
  EXPECT_EQ(tokens.lineColByPosition(4).line, 2u);
  EXPECT_EQ(tokens.lineColByPosition(4).column, 2u);
  // строка 3 (после '\n' на позиции 5)
  EXPECT_EQ(tokens.lineColByPosition(6).line, 3u);
  EXPECT_EQ(tokens.lineColByPosition(6).column, 1u);
  EXPECT_EQ(tokens.lineColByPosition(7).line, 3u);
  EXPECT_EQ(tokens.lineColByPosition(7).column, 2u);
}

TEST(Tokens, DiagnosticReportsCorrectLine)
{
  // незакрытая скобка на третьей строке -> диагностика должна указывать "line 3"
  auto tokens = Tokens::fromString("a\nb\n(");
  tokens.tokenize();
  ASSERT_FALSE(tokens.diagnostics().empty());
  bool found = false;
  for (const auto &d : tokens.diagnostics()) {
    if (d.code == DiagnosticMsgCode::UNCLOSED_TOKEN) {
      ASSERT_FALSE(d.lines.empty());
      EXPECT_NE(d.lines[0].find("line 3|"), std::string::npos) << d.lines[0];
      found = true;
    }
  }
  EXPECT_TRUE(found);
}

// ----------------------------------------------------------------------------
// Unicode: буква определяется по Unicode (через ICU), идентификатор может быть
// не на латинице. Исходники в UTF-8, позиции/длины токенов - в байтах.
// ----------------------------------------------------------------------------

TEST(Tokens, UnicodeRussianIdentifier)
{
  const std::vector<Tok> tokVec = lex("привет");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "привет");
}

TEST(Tokens, UnicodeChineseIdentifier)
{
  const std::vector<Tok> tokVec = lex("变量");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "变量");
}

TEST(Tokens, UnicodeGreekIdentifier)
{
  const std::vector<Tok> tokVec = lex("αβγ");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "αβγ");
}

TEST(Tokens, UnicodeMixedScriptsSeparated)
{
  const std::vector<Tok>       tokVec   = lex("привет 变量 αβγ hello");
  const std::vector<TokenKind> expected = {
      TokenKind::ID,
      TokenKind::ID,
      TokenKind::ID,
      TokenKind::ID,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[0].text, "привет");
  EXPECT_EQ(tokVec[1].text, "变量");
  EXPECT_EQ(tokVec[2].text, "αβγ");
  EXPECT_EQ(tokVec[3].text, "hello");
}

TEST(Tokens, UnicodeIdentifierWithDigitsAndUnderscore)
{
  // буквы Unicode + цифры + '_' внутри идентификатора
  const std::vector<Tok> tokVec = lex("счёт_2 变量3");
  ASSERT_EQ(tokVec.size(), 2u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "счёт_2");
  EXPECT_EQ(tokVec[1].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[1].text, "变量3");
}

TEST(Tokens, UnicodeWithOperatorsAndNumber)
{
  const std::vector<Tok>       tokVec   = lex("переменная := 5 + δ");
  const std::vector<TokenKind> expected = {
      TokenKind::ID,
      TokenKind::OpColonEq,
      TokenKind::Number,
      TokenKind::OpPlus,
      TokenKind::ID,
  };
  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_EQ(tokVec[0].text, "переменная");
  EXPECT_EQ(tokVec[4].text, "δ");
}

TEST(Tokens, UnicodeInsideParenthesesAndOpenClose)
{
  auto                         tokens   = Tokens::fromString("if ( переменная ) if_");
  const std::vector<Tok>       tokVec   = lex(tokens);
  const std::vector<TokenKind> expected = {
      TokenKind::LID,
      TokenKind::LParenthesis,
      TokenKind::ID,
      TokenKind::RParenthesis,
      TokenKind::RID,
  };

  EXPECT_EQ(kinds(tokVec), expected);
  EXPECT_TRUE(tokens.diagnostics().empty());
  EXPECT_EQ(tokVec[1].positionClose, tokVec[3].positionToken); // ( <-> )
  EXPECT_EQ(tokVec[0].positionClose, tokVec[4].positionToken); // if <-> if_
}

TEST(Tokens, UnicodeByteLengthAndPositions)
{
  // Каждая кириллическая буква в UTF-8 занимает 2 байта.
  const std::string      src    = "ab мир";
  Tokens                 tokens = Tokens::fromString(src);
  const std::vector<Tok> tokVec = lex(tokens);
  ASSERT_EQ(tokVec.size(), 2u);
  EXPECT_EQ(tokVec[0].text, "ab");
  EXPECT_EQ(tokVec[1].text, "мир");
  // "мир" начинается с байта 3 и занимает 6 байт
  const auto ref = tokens.tokenByPosition(tokVec[1].positionToken);
  EXPECT_EQ(ref.positionTxt, 3u);
  EXPECT_EQ(ref.length, 6u);
}

TEST(Tokens, UnicodeLongIdentifierUses16Bit)
{
  // 200 кириллических букв = 400 байт > 255 -> должен выбраться 16-битный вариант.
  std::string longId;
  for (int k = 0; k < 200; ++k) {
    longId += "я"; // 2 байта
  }
  const std::vector<Tok> tokVec = lex(longId);
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID16);
  EXPECT_EQ(tokVec[0].text, longId);
}

TEST(Tokens, UnicodeOpenCloseIdentifierStaysAscii)
{
  // OPEN_IDS заданы латиницей; кириллический "if" - это обычный ID, а не LID.
  const std::vector<Tok> tokVec = lex("ифъ");
  ASSERT_EQ(tokVec.size(), 1u);
  EXPECT_EQ(tokVec[0].kind, TokenKind::ID);
  EXPECT_EQ(tokVec[0].text, "ифъ");
}
