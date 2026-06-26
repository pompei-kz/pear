//
// Created by pompei on 2026-06-26.
//

#pragma once
#include "Tokens.h"

namespace lang {

  class Lexer
  {
    std::unordered_map<std::string, std::unique_ptr<Tokens>> moduleContent_{};

  public:
    Lexer()  = default;
    ~Lexer() = default;

    void put(std::string path, std::unique_ptr<Tokens> tokens);

    Tokens *get(std::string_view path);

    void generateAst();
  };

} // namespace lang
