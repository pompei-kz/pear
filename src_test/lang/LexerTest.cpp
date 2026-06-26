//
// Created by pompei on 2026-06-26.
//

#include "lang/Tokens.h"

#include <gtest/gtest.h>


template <std::size_t N>
struct FixedString {
    std::array<char, N> data{};

    constexpr std::string_view view() const {
        return {data.data(), N - 1}; // без завершающего '\0'
    }

    constexpr operator std::string_view() const {
        return view();
    }
};

template <std::size_t N>
consteval auto dedent(const char (&src)[N])
{
    // ---------- ищем минимальный отступ ----------
    std::size_t minIndent = SIZE_MAX;
    bool firstLine = true;

    std::size_t i = 0;

    while (i < N - 1) {
        std::size_t indent = 0;

        while (i < N - 1 && src[i] == ' ') {
            ++indent;
            ++i;
        }

        bool empty = true;
        std::size_t j = i;

        while (j < N - 1 && src[j] != '\n') {
            empty = false;
            ++j;
        }

        if (!empty) {
            if (firstLine) {
                firstLine = false;
            } else {
                if (indent < minIndent)
                    minIndent = indent;
            }
        }

        i = j;
        if (i < N - 1)
            ++i;
    }

    if (minIndent == SIZE_MAX)
        minIndent = 0;

    // ---------- считаем итоговый размер ----------

    std::size_t outSize = 1; // '\0'

    i = 0;
    firstLine = true;

    while (i < N - 1) {

        std::size_t indent = 0;
        while (i < N - 1 && src[i] == ' ') {
            ++indent;
            ++i;
        }

        if (!firstLine) {
            indent = std::min(indent, minIndent);
        }

        firstLine = false;

        outSize += (i - indent);

        while (i < N - 1 && src[i] != '\n') {
            ++outSize;
            ++i;
        }

        if (i < N - 1) {
            ++outSize;
            ++i;
        }
    }

    FixedString<outSize> out{};

    // ---------- копирование ----------

    std::size_t o = 0;

    i = 0;
    firstLine = true;

    while (i < N - 1) {

        std::size_t indent = 0;
        while (i < N - 1 && src[i] == ' ') {
            ++indent;
            ++i;
        }

        if (!firstLine) {
            indent = std::min(indent, minIndent);
        }

        firstLine = false;

        i -= indent;

        while (indent--)
            ++i;

        while (i < N - 1 && src[i] != '\n')
            out.data[o++] = src[i++];

        if (i < N - 1)
            out.data[o++] = src[i++];
    }

    out.data[o] = '\0';

    return out;
}


TEST(Lexer, Empty)
{
  lang::Tokens tokens = lang::Tokens::fromString(dedent(R"END(
    Первая строка
    Вторая строка
    Третья строка
  )END").view());

  tokens.tokenize();

  lang::TokenRef ref = tokens.tokenByPosition(0);

  std::string txt = tokens.extractTokenText(ref);

  std::cout << txt << std::endl;
}
