//
// Created by pompei on 2026-06-26.
//

#pragma once
#include "Tokens.h"
#include "ast/FileAst.h"

#include <nlohmann/json.hpp>

namespace lang {

  class Lexer
  {
    std::unordered_map<std::string, std::unique_ptr<ast::FileAst>> moduleContent_{};

  public:
    Lexer()  = default;
    ~Lexer() = default;

    void put(std::string path, std::unique_ptr<Tokens> tokens);

    Tokens *getTokens(std::string_view path);

    ast::FileAst *getFileAst(std::string_view path);

    void generateAst();

    nlohmann::json astToJson();
  };

} // namespace lang
