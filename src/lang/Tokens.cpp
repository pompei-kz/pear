//
// Created by pompei on 2026-06-24.
//

#include "Tokens.h"

#include "TokenConstants.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string_view>

#include <unicode/uchar.h>
#include <unicode/utf8.h>

namespace lang {

  namespace {
    constexpr std::uint32_t MAX_8  = 0xFFu;
    constexpr std::uint32_t MAX_16 = 0xFFFFu;

    bool isDigit(const char c)
    {
      return c >= '0' && c <= '9';
    }

    // Декодирует кодовую точку UTF-8, начинающуюся в байте i; cpLen - её длина в байтах.
    // Возвращает U_SENTINEL (<0) для некорректной последовательности (cpLen всё равно >= 1).
    UChar32 decodeUtf8(const std::string_view src, const std::size_t i, std::size_t &cpLen)
    {
      UChar32       c   = U_SENTINEL;
      int32_t       idx = static_cast<int32_t>(i);
      const int32_t len = static_cast<int32_t>(src.size());
      U8_NEXT(reinterpret_cast<const uint8_t *>(src.data()), idx, len, c);
      cpLen = static_cast<std::size_t>(idx) - i;
      if (cpLen == 0) {
        cpLen = 1; // защита от зацикливания
      }
      return c;
    }

    // Буква Unicode - может начинать идентификатор (латиница, кириллица, греческий, ханьцзы и т.д.).
    bool isIdentStart(const UChar32 c)
    {
      return c >= 0 && u_isalpha(c);
    }

    // Буква/цифра Unicode или '_' - может продолжать идентификатор.
    bool isIdentContinue(const UChar32 c)
    {
      return c >= 0 && (u_isalnum(c) || c == U'_');
    }

    // Понятное имя открывающего токена для диагностических сообщений.
    std::string openerName(const TokenKind kind, const std::string_view text)
    {
      switch (kind) {
        case TokenKind::LParenthesis: return "(";
        case TokenKind::LBrace: return "{";
        case TokenKind::LID: return std::string(text);
        case TokenKind::TxtOpen:
        case TokenKind::TxtOpen16: return std::string(text);
        default: return std::string(text);
      }
    }
  } // namespace

  void Tokens::indexLines()
  {
    lines_.clear();
    for (std::uint32_t k = 0; k < codeBytes_.size(); ++k) {
      if (codeBytes_[k] == std::byte{'\n'}) {
        lines_.push_back(k);
      }
    }
  }

  Tokens::LineCol Tokens::lineColByPosition(const std::uint32_t position) const
  {
    const unsigned pos       = std::min<std::uint32_t>(position, static_cast<std::uint32_t>(codeBytes_.size()));
    // Сколько переносов строки строго до pos - столько строк позади.
    const auto     it        = std::ranges::lower_bound(lines_, pos);
    const uint32_t before    = static_cast<std::uint32_t>(it - lines_.begin());
    const uint32_t lineStart = (before == 0) ? 0 : (lines_[before - 1] + 1);
    return {.line = before + 1, .column = pos - lineStart + 1};
  }

  /**
   * Формирует фрагмент исходного текста с подчёркиванием места ошибки, например:
   *   line 18| some code with ERROR PLACE in the program
   *                           ^^^^^^^^^^^ пояснение
   */
  std::string Tokens::formatSpan(const std::uint32_t position, const std::uint32_t length, const std::string_view note) const
  {
    const std::string_view src(reinterpret_cast<const char *>(codeBytes_.data()), codeBytes_.size());
    const unsigned         pos = std::min<std::uint32_t>(position, static_cast<std::uint32_t>(src.size()));

    // По lines_ быстро находим границы строки и её номер.
    const auto     it        = std::lower_bound(lines_.begin(), lines_.end(), pos);
    const uint32_t before    = static_cast<std::uint32_t>(it - lines_.begin());
    const uint32_t lineStart = (before == 0) ? 0 : (lines_[before - 1] + 1);
    const uint32_t lineEnd   = (before < lines_.size()) ? lines_[before] : static_cast<std::uint32_t>(src.size());

    const auto [lineNo, col] = lineColByPosition(pos);

    const std::string prefix = std::format("line {}| ", lineNo);
    const std::string lineText(src.substr(lineStart, lineEnd - lineStart));

    std::uint32_t caretLen = std::min<std::uint32_t>(length, lineEnd - pos);
    if (caretLen == 0) {
      caretLen = 1;
    }

    std::string caret(prefix.size() + (col - 1), ' ');
    caret += std::string(caretLen, '^');
    if (!note.empty()) {
      caret += ' ';
      caret += note;
    }

    return prefix + lineText + "\n" + caret;
  }

  Tokens::Tokens(const std::filesystem::path &filePath)
  {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
      throw std::runtime_error(std::format("rjmB8jdMze :: Cannot open file: {}", filePath.string()));
    }

    file.seekg(0, std::ios::end);
    const size_t size = file.tellg();
    file.seekg(0);

    codeBytes_.resize(size);

    if (size != 0 && !file.read(reinterpret_cast<char *>(codeBytes_.data()), size)) {
      throw std::runtime_error(std::format("RayaPvBUw1 :: Cannot read file, {}", filePath.string()));
    }
  }

  Tokens Tokens::fromString(const std::string_view source)
  {
    Tokens tokens;
    tokens.codeBytes_.resize(source.size());
    std::memcpy(tokens.codeBytes_.data(), source.data(), source.size());
    return tokens;
  }

  std::unique_ptr<Tokens> Tokens::ptrFromString(const std::string_view source)
  {
    auto tokens = std::make_unique<Tokens>();
    tokens->codeBytes_.resize(source.size());
    std::memcpy(tokens->codeBytes_.data(), source.data(), source.size());
    return tokens;
  }

  void Tokens::tokenize()
  {
    tokenBytes_.clear();
    diagnostics_.clear();
    indexLines();

    const std::string_view src(reinterpret_cast<const char *>(codeBytes_.data()), codeBytes_.size());
    const std::size_t      n = src.size();

    // ---- запись токенов ----------------------------------------------------
    auto putU8  = [&](const std::uint32_t v) { tokenBytes_.push_back(std::byte{static_cast<std::uint8_t>(v & 0xFFu)}); };
    auto putU16 = [&](const std::uint32_t v) {
      putU8(v);
      putU8(v >> 8);
    };
    auto putU32 = [&](const std::uint32_t v) {
      putU16(v);
      putU16(v >> 16);
    };
    auto patchU32 = [&](const std::size_t off, const std::uint32_t v) {
      tokenBytes_[off + 0] = std::byte{static_cast<std::uint8_t>(v & 0xFFu)};
      tokenBytes_[off + 1] = std::byte{static_cast<std::uint8_t>((v >> 8) & 0xFFu)};
      tokenBytes_[off + 2] = std::byte{static_cast<std::uint8_t>((v >> 16) & 0xFFu)};
      tokenBytes_[off + 3] = std::byte{static_cast<std::uint8_t>((v >> 24) & 0xFFu)};
    };

    struct Emitted
    {
      std::uint32_t tokenPos;
      std::size_t   closeOff; // смещение поля PositionClose (валидно только если у вида есть hasClose)
    };

    // Пишет один токен и возвращает его позицию (+ смещение поля PositionClose для патча).
    auto emit = [&](const TokenKind kind, const std::uint32_t srcPos, const std::uint32_t length) -> Emitted {
      const auto tokenPos = static_cast<std::uint32_t>(tokenBytes_.size());
      const auto layout   = tokenLayout(kind);

      putU8(static_cast<std::uint8_t>(kind));
      putU32(srcPos);

      std::size_t closeOff = 0;
      if (layout.hasClose) {
        closeOff = tokenBytes_.size();
        putU32(0); // заполнится позже, когда найдём закрывающий токен
      }

      if (layout.lengthBytes == 1) {
        putU8(length);
      } else if (layout.lengthBytes == 2) {
        putU16(length);
      }

      return {tokenPos, closeOff};
    };

    // ---- диагностика -------------------------------------------------------
    auto pushDiag =
        [&](const DiagnosticMsgCode code, std::string msg, std::unordered_map<std::string, std::string> params, std::vector<std::string> lines) {
          diagnostics_.push_back(DiagnosticMsg{
              .severity   = DiagnosticMsgSeverity::ERROR,
              .code       = code,
              .msg        = std::move(msg),
              .msg_params = std::move(params),
              .lines      = std::move(lines),
          });
        };

    // ---- выбор 8/16-битного варианта длины --------------------------------
    // Для видов токенов, у которых есть и 8-, и 16-битный вариант.
    auto choose16 = [&](const TokenKind k8, const TokenKind k16, std::uint32_t &length, const std::uint32_t srcPos) -> TokenKind {
      if (length > MAX_16) {
        pushDiag(DiagnosticMsgCode::TOKEN_TOO_LONG,
                 "Токен длиной {LEN} байт не помещается в 16 бит и обрезан до {MAX} байт",
                 {{"LEN", std::to_string(length)}, {"MAX", std::to_string(MAX_16)}},
                 {formatSpan(srcPos, MAX_16, "обрезано здесь")});
        length = MAX_16;
      }
      return length <= MAX_8 ? k8 : k16;
    };

    // Для видов токенов, у которых есть только 8-битный вариант длины (Number, LID, RID).
    auto cap8 = [&](std::uint32_t &length, const std::uint32_t srcPos) {
      if (length > MAX_8) {
        pushDiag(DiagnosticMsgCode::TOKEN_TOO_LONG,
                 "Токен длиной {LEN} байт не помещается в 8 бит и обрезан до {MAX} байт",
                 {{"LEN", std::to_string(length)}, {"MAX", std::to_string(MAX_8)}},
                 {formatSpan(srcPos, MAX_8, "обрезано здесь")});
        length = MAX_8;
      }
    };

    // ---- стек открытых токенов (скобки / LID / TxtOpen) -------------------
    struct OpenEntry
    {
      TokenKind     kind;     // вид открывающего токена
      std::uint32_t srcPos;   // позиция в исходном тексте
      std::uint32_t srcLen;   // длина в исходном тексте
      std::size_t   closeOff; // смещение поля PositionClose в массиве токенов
    };
    std::vector<OpenEntry> stack;

    // Сообщение о неправильной парности: какой токен открыт, чем (где открыто то, чем он закрыт), и где закрыт.
    auto diagMismatch = [&](const OpenEntry    &opened,
                            const std::uint32_t closerOpenerSrc,
                            const std::uint32_t closerOpenerLen,
                            const std::uint32_t closerSrc,
                            const std::uint32_t closerLen) {
      const std::string name = openerName(opened.kind, src.substr(opened.srcPos, opened.srcLen));
      pushDiag(DiagnosticMsgCode::MISMATCHED_PAIR,
               "Нарушена парность: токен {OPENED} закрыт неправильно",
               {{"OPENED", name}},
               {
                   formatSpan(opened.srcPos, opened.srcLen, "здесь он открыт"),
                   formatSpan(closerOpenerSrc, closerOpenerLen, "здесь открыт тот, чем он закрыт"),
                   formatSpan(closerSrc, closerLen, "здесь он закрыт неправильно"),
               });
    };

    // Принудительно закрывает все открытые токены, находящиеся ВЫШЕ stack[idx]
    // (они открыты, но закрыты не своим закрывающим). Привязывает их к токену closerTokenPos.
    auto forceCloseAbove =
        [&](const std::size_t idx, const std::uint32_t closerTokenPos, const std::uint32_t closerSrc, const std::uint32_t closerLen) {
          const std::uint32_t closerOpenerSrc = stack[idx].srcPos;
          const std::uint32_t closerOpenerLen = stack[idx].srcLen;
          for (std::size_t s = stack.size(); s-- > idx + 1;) {
            diagMismatch(stack[s], closerOpenerSrc, closerOpenerLen, closerSrc, closerLen);
            patchU32(stack[s].closeOff, closerTokenPos);
          }
          stack.resize(idx + 1);
        };

    // Возвращает индекс ближайшего сверху открытого токена данного вида (-1 если нет).
    auto findOpen = [&](const TokenKind kind) -> long long {
      for (std::size_t s = stack.size(); s-- > 0;) {
        if (stack[s].kind == kind) {
          return static_cast<long long>(s);
        }
      }
      return -1;
    };

    // Обрабатывает закрывающий токен (RParenthesis / RBrace / RID), уже записанный в closerTokenPos.
    auto closeWith =
        [&](const TokenKind expectedOpener, const std::uint32_t closerTokenPos, const std::uint32_t closerSrc, const std::uint32_t closerLen) {
          const long long idx = findOpen(expectedOpener);
          if (idx < 0) {
            pushDiag(DiagnosticMsgCode::UNMATCHED_CLOSER,
                     "Закрывающий токен {TOKEN} без открывающего",
                     {{"TOKEN", std::string(src.substr(closerSrc, closerLen))}},
                     {formatSpan(closerSrc, closerLen, "нет открывающего")});
            return;
          }
          forceCloseAbove(idx, closerTokenPos, closerSrc, closerLen);
          patchU32(stack.back().closeOff, closerTokenPos);
          stack.pop_back();
        };

    // ---- основной цикл -----------------------------------------------------
    std::size_t i = 0;
    while (i < n) {
      const char c = src[i];

      // пробелы
      if (c == ' ' || c == '\t' || c == '\r') {
        ++i;
        continue;
      }

      // перенос строки
      if (c == '\n') {
        emit(TokenKind::NL, static_cast<std::uint32_t>(i), 1);
        ++i;
        continue;
      }

      // Комментарии: \\ однострочный, \* ... *\ многострочный
      if (c == '\\') {
        if (i + 1 < n && src[i + 1] == '\\') {
          const std::size_t start = i;
          i += 2;
          while (i < n && src[i] != '\n') {
            ++i;
          }
          std::uint32_t   len  = static_cast<std::uint32_t>(i - start);
          const TokenKind kind = choose16(TokenKind::CommentOne, TokenKind::CommentOne16, len, static_cast<std::uint32_t>(start));
          emit(kind, static_cast<std::uint32_t>(start), len);
          continue;
        }
        if (i + 1 < n && src[i + 1] == '*') {
          const std::size_t start = i;
          i += 2;
          bool closed = false;
          while (i + 1 < n) {
            if (src[i] == '*' && src[i + 1] == '\\') {
              i += 2;
              closed = true;
              break;
            }
            ++i;
          }
          if (!closed) {
            i = n;
            pushDiag(DiagnosticMsgCode::UNTERMINATED_COMMENT,
                     "Многострочный комментарий не закрыт (ожидался `*\\`)",
                     {},
                     {formatSpan(static_cast<std::uint32_t>(start), 2, "комментарий начат здесь")});
          }
          std::uint32_t   len  = static_cast<std::uint32_t>(i - start);
          const TokenKind kind = choose16(TokenKind::CommentMul, TokenKind::CommentMul16, len, static_cast<std::uint32_t>(start));
          emit(kind, static_cast<std::uint32_t>(start), len);
          continue;
        }
        // одиночный `\` - неожиданный символ
        pushDiag(DiagnosticMsgCode::UNEXPECTED_CHAR,
                 "5DwByWvXOc :: Неожиданный символ `\\`",
                 {},
                 {formatSpan(static_cast<std::uint32_t>(i), 1, "здесь")});
        ++i;
        continue;
      }

      // идентификаторы / ключевые слова / буквенные операторы (AND/OR/XOR/NOT)
      // Буква определяется по Unicode (через ICU), поэтому идентификатор может быть не на латинице.
      {
        std::size_t   startCpLen = 0;
        const UChar32 startCp    = decodeUtf8(src, i, startCpLen);

        if (isIdentStart(startCp)) {
          const std::size_t start = i;
          i += startCpLen;
          while (i < n) {
            std::size_t   contLen = 0;
            const UChar32 contCp  = decodeUtf8(src, i, contLen);
            if (!isIdentContinue(contCp)) {
              break;
            }
            i += contLen;
          }

          const std::string_view word   = src.substr(start, i - start);
          std::uint32_t          len    = static_cast<std::uint32_t>(word.size());
          const auto             srcPos = static_cast<std::uint32_t>(start);

          // RID: закрывающий идентификатор `<open>_`
          if (word.size() >= 2 && word.back() == '_' && OPEN_IDS.contains(word.substr(0, word.size() - 1))) {
            cap8(len, srcPos);
            const Emitted e = emit(TokenKind::RID, srcPos, len);
            closeWith(TokenKind::LID, e.tokenPos, srcPos, len);
            continue;
          }

          // LID: открывающий идентификатор
          if (OPEN_IDS.contains(word)) {
            cap8(len, srcPos);
            const Emitted e = emit(TokenKind::LID, srcPos, len);
            stack.push_back({TokenKind::LID, srcPos, len, e.closeOff});
            continue;
          }

          // буквенный оператор
          if (const auto it = OPERATORS.find(word); it != OPERATORS.end()) {
            emit(it->second, srcPos, len);
            continue;
          }

          // обычный идентификатор
          const TokenKind kind = choose16(TokenKind::ID, TokenKind::ID16, len, srcPos);
          emit(kind, srcPos, len);
          continue;
        }
      }

      // числа
      if (isDigit(c)) {
        const std::size_t start = i;
        ++i;
        while (i < n && isDigit(src[i])) {
          ++i;
        }

        // экспонента: E/e [+/-] цифры
        if (i < n && (src[i] == 'e' || src[i] == 'E')) {
          std::size_t j = i + 1;
          if (j < n && (src[j] == '+' || src[j] == '-')) {
            ++j;
          }
          if (j < n && isDigit(src[j])) {
            i = j;
            while (i < n && isDigit(src[i])) {
              ++i;
            }
          }
        }

        std::uint32_t len = static_cast<std::uint32_t>(i - start);
        cap8(len, static_cast<std::uint32_t>(start));
        emit(TokenKind::Number, static_cast<std::uint32_t>(start), len);
        continue;
      }

      // круглые скобки
      if (c == '(') {
        const Emitted e = emit(TokenKind::LParenthesis, static_cast<std::uint32_t>(i), 1);
        stack.push_back({TokenKind::LParenthesis, static_cast<std::uint32_t>(i), 1, e.closeOff});
        ++i;
        continue;
      }

      if (c == ')') {
        const Emitted e = emit(TokenKind::RParenthesis, static_cast<std::uint32_t>(i), 1);
        closeWith(TokenKind::LParenthesis, e.tokenPos, static_cast<std::uint32_t>(i), 1);
        ++i;
        continue;
      }

      // фигурная открывающая скобка
      if (c == '{') {
        const Emitted e = emit(TokenKind::LBrace, static_cast<std::uint32_t>(i), 1);
        stack.push_back({TokenKind::LBrace, static_cast<std::uint32_t>(i), 1, e.closeOff});
        ++i;
        continue;
      }

      // фигурная закрывающая `}` - либо RBrace, либо возврат в текстовую константу
      if (c == '}') {
        // ближайшая сверху LBrace или TxtOpen
        long long idx = -1;
        for (std::size_t s = stack.size(); s-- > 0;) {
          if (stack[s].kind == TokenKind::LBrace || stack[s].kind == TokenKind::TxtOpen) {
            idx = static_cast<long long>(s);
            break;
          }
        }

        if (idx < 0) {
          pushDiag(DiagnosticMsgCode::UNMATCHED_CLOSER,
                   "Закрывающая `}` без открывающей",
                   {},
                   {formatSpan(static_cast<std::uint32_t>(i), 1, "нет открывающей")});
          ++i;
          continue;
        }

        if (stack[static_cast<std::size_t>(idx)].kind == TokenKind::LBrace) {
          const Emitted e = emit(TokenKind::RBrace, static_cast<std::uint32_t>(i), 1);
          forceCloseAbove(idx, e.tokenPos, static_cast<std::uint32_t>(i), 1);
          patchU32(stack.back().closeOff, e.tokenPos);
          stack.pop_back();
          ++i;
          continue;
        }

        // TxtOpen на вершине -> сканируем текст `}текст{` (TxtInner) или `}текст]` (TxtClose)
        const std::size_t start = i;
        std::size_t       j     = i + 1;
        char              delim = 0;
        while (j < n) {
          if (src[j] == '{' || src[j] == ']') {
            delim = src[j];
            break;
          }
          ++j;
        }

        if (delim == '{') {
          i                    = j + 1;
          std::uint32_t   len  = static_cast<std::uint32_t>(i - start);
          const TokenKind kind = choose16(TokenKind::TxtInner, TokenKind::TxtInner16, len, static_cast<std::uint32_t>(start));
          const Emitted   e    = emit(kind, static_cast<std::uint32_t>(start), len);
          forceCloseAbove(idx, e.tokenPos, static_cast<std::uint32_t>(start), len);
          // TxtOpen остаётся открытым (выражение продолжается)
          continue;
        }

        // `]` или конец файла -> TxtClose, закрывает TxtOpen
        const bool terminated = (delim == ']');
        i                     = terminated ? j + 1 : n;
        std::uint32_t   len   = static_cast<std::uint32_t>(i - start);
        const TokenKind kind  = choose16(TokenKind::TxtClose, TokenKind::TxtClose16, len, static_cast<std::uint32_t>(start));
        const Emitted   e     = emit(kind, static_cast<std::uint32_t>(start), len);
        forceCloseAbove(idx, e.tokenPos, static_cast<std::uint32_t>(start), len);
        patchU32(stack.back().closeOff, e.tokenPos);
        stack.pop_back();

        if (!terminated) {
          pushDiag(DiagnosticMsgCode::UNTERMINATED_TEXT,
                   "Текстовая константа не закрыта (ожидался `]`)",
                   {},
                   {formatSpan(static_cast<std::uint32_t>(start), 1, "не закрыто")});
        }
        continue;
      }

      // текстовая константа `[...]`
      if (c == '[') {
        const std::size_t start = i;
        std::size_t       j     = i + 1;
        char              delim = 0;
        while (j < n) {
          if (src[j] == '{' || src[j] == ']') {
            delim = src[j];
            break;
          }
          ++j;
        }

        if (delim == '{') {
          i                    = j + 1;
          std::uint32_t   len  = static_cast<std::uint32_t>(i - start);
          const TokenKind kind = choose16(TokenKind::TxtOpen, TokenKind::TxtOpen16, len, static_cast<std::uint32_t>(start));
          const Emitted   e    = emit(kind, static_cast<std::uint32_t>(start), len);
          stack.push_back({TokenKind::TxtOpen, static_cast<std::uint32_t>(start), len, e.closeOff});
          continue;
        }

        const bool terminated = (delim == ']');
        i                     = terminated ? j + 1 : n;
        std::uint32_t   len   = static_cast<std::uint32_t>(i - start);
        const TokenKind kind  = choose16(TokenKind::Txt, TokenKind::Txt16, len, static_cast<std::uint32_t>(start));

        emit(kind, static_cast<std::uint32_t>(start), len);

        if (!terminated) {
          pushDiag(DiagnosticMsgCode::UNTERMINATED_TEXT,
                   "Текстовая константа не закрыта (ожидался `]`)",
                   {},
                   {formatSpan(static_cast<std::uint32_t>(start), 1, "не закрыто")});
        }
        continue;
      }

      // одиночная `]` вне текстовой константы
      if (c == ']') {
        pushDiag(DiagnosticMsgCode::UNEXPECTED_CHAR,
                 "eJSwhCYDfi :: Неожиданный символ `]`",
                 {},
                 {formatSpan(static_cast<std::uint32_t>(i), 1, "здесь")});
        ++i;
        continue;
      }

      // операторы - жадный механизм (самый длинный из OPERATORS)
      {
        bool              matched = false;
        const std::size_t maxLen  = std::min<std::size_t>(3, n - i);

        for (std::size_t l = maxLen; l >= 1; --l) {
          const std::string_view candidate = src.substr(i, l);
          if (const auto it = OPERATORS.find(candidate); it != OPERATORS.end()) {
            emit(it->second, static_cast<std::uint32_t>(i), static_cast<std::uint32_t>(l));
            i += l;
            matched = true;
            break;
          }
        }
        if (matched) {
          continue;
        }
      }

      // неизвестный символ (возможно, многобайтовый Unicode)
      {
        std::size_t   cpLen = 0;
        const UChar32 cp    = decodeUtf8(src, i, cpLen);
        std::string   ch    = (cp >= 0) ? std::string(src.substr(i, cpLen)) : std::string(1, c);
        pushDiag(DiagnosticMsgCode::UNEXPECTED_CHAR,
                 "95Gjs3aiA9 :: Неожиданный символ `{CHAR}`",
                 {{"CHAR", std::move(ch)}},
                 {formatSpan(static_cast<std::uint32_t>(i), static_cast<std::uint32_t>(cpLen), "здесь")});
        i += cpLen;
      }
    }

    // оставшиеся открытые токены так и не закрыты
    for (const auto &entry : stack) {
      const std::string name = openerName(entry.kind, src.substr(entry.srcPos, entry.srcLen));
      pushDiag(DiagnosticMsgCode::UNCLOSED_TOKEN,
               "Токен {OPENED} открыт, но не закрыт",
               {{"OPENED", name}},
               {formatSpan(entry.srcPos, entry.srcLen, "здесь он открыт")});
    }
  }

  TokenRef Tokens::tokenByPosition(const uint32_t position)
  {
    TokenRef    ref{};
    std::size_t off = position;

    auto readU8  = [&]() -> std::uint32_t { return static_cast<std::uint32_t>(tokenBytes_[off++]); };
    auto readU16 = [&]() -> std::uint32_t {
      const std::uint32_t lo = readU8();
      const std::uint32_t hi = readU8();
      return lo | (hi << 8);
    };
    auto readU32 = [&]() -> std::uint32_t {
      const std::uint32_t lo = readU16();
      const std::uint32_t hi = readU16();
      return lo | (hi << 16);
    };

    const TokenKind kind = static_cast<TokenKind>(readU8());
    ref.kind             = kind;
    ref.positionToken    = position;
    ref.positionTxt      = readU32();

    const TokenLayout layout = tokenLayout(kind);
    if (layout.hasClose) {
      ref.positionClose = readU32();
    } else {
      ref.positionClose = 0;
    }

    if (layout.lengthBytes == 0) {
      ref.length = marker_len(kind);
    } else if (layout.lengthBytes == 1) {
      ref.length = static_cast<std::uint16_t>(readU8());
    } else {
      ref.length = static_cast<std::uint16_t>(readU16());
    }

    ref.positionNext = (off >= tokenBytes_.size()) ? 0 : static_cast<std::uint32_t>(off);
    return ref;
  }

  std::string Tokens::extractTokenText(const TokenRef &tokenRef) const
  {
    if (tokenRef.positionTxt > codeBytes_.size()) {
      return {};
    }
    const std::size_t available = codeBytes_.size() - tokenRef.positionTxt;
    const std::size_t len       = std::min<std::size_t>(tokenRef.length, available);
    return std::string(reinterpret_cast<const char *>(codeBytes_.data()) + tokenRef.positionTxt, len);
  }

  std::vector<TokenRef> Tokens::oneLevelTokenRefList(const uint32_t positionStart, const uint32_t positionEnd)
  {
    std::vector<TokenRef> result{};

    uint32_t position = positionStart;

    if (positionStart == 0 && positionEnd == 0) {
      const TokenRef ref           = tokenByPosition(positionStart);
      const uint32_t positionClose = ref.positionClose;

      result.push_back(ref);

      if (positionClose > 0) {
        const TokenRef close = tokenByPosition(positionClose);
        position             = close.positionNext;
      } else {
        position = ref.positionNext;
      }
    }

    for (;;) {

      if (position == 0 || position == positionEnd) {
        return result;
      }

      TokenRef ref = tokenByPosition(position);
      result.push_back(ref);

      const uint32_t positionClose = ref.positionClose;

      if (positionClose > 0) {
        const TokenRef close = tokenByPosition(positionClose);
        position             = close.positionNext;
      } else {
        position = ref.positionNext;
      }
    }
  }

  std::vector<TokenRef> Tokens::oneLevelTokenRefChildren(const TokenRef *tokenParent)
  {
    if (tokenParent) {
      if (tokenParent->positionClose == 0) {
        return {};
      }

      return oneLevelTokenRefList(tokenParent->positionNext, tokenParent->positionClose);
    }

    return {};
  }

} // namespace lang
