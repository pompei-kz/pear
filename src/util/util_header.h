//
// Created by pompei on 2026-06-26.
//

#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

template <std::size_t N> struct FixedString
{
  std::array<char, N> data{};
  std::size_t         size_ = 0; // фактическая длина (data может быть с запасом)

  constexpr std::string_view view() const { return {data.data(), size_}; }

  constexpr operator std::string_view() const { return view(); }
};

template <std::size_t N> consteval auto dedent(const char (&src)[N])
{
  constexpr std::size_t len = N - 1; // без завершающего '\0'

  // Срезаем ведущий перенос строки от R"END(\n...
  const std::size_t start = (len > 0 && src[0] == '\n') ? 1 : 0;

  // ---------- ищем минимальный отступ по непустым строкам ----------
  std::size_t minIndent = SIZE_MAX;

  for (std::size_t i = start; i < len;) {
    std::size_t indent = 0;
    while (i < len && src[i] == ' ') {
      ++indent;
      ++i;
    }

    // Пустая строка (только пробелы) в расчёте отступа не участвует.
    const bool blank = (i >= len || src[i] == '\n');
    if (!blank && indent < minIndent) minIndent = indent;

    while (i < len && src[i] != '\n')
      ++i;
    if (i < len) ++i; // пропускаем '\n'
  }

  if (minIndent == SIZE_MAX) minIndent = 0;

  // ---------- копирование ----------
  // dedent только удаляет символы, поэтому буфера размером с вход всегда хватает;
  // фактическую длину запоминаем в out.size_.
  FixedString<len> out{};
  std::size_t      o = 0;

  for (std::size_t i = start; i < len;) {
    // снимаем с начала строки не более minIndent пробелов
    std::size_t removed = 0;
    while (removed < minIndent && i < len && src[i] == ' ') {
      ++removed;
      ++i;
    }

    while (i < len && src[i] != '\n')
      out.data[o++] = src[i++];
    if (i < len) out.data[o++] = src[i++]; // переносим '\n'
  }

  out.size_ = o;

  return out;
}

#define DEDENT(x) (dedent(x).view())
