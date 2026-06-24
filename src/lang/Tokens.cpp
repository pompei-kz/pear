//
// Created by pompei on 2026-06-24.
//

#include "Tokens.h"

namespace lang {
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

    if (!file.read(reinterpret_cast<char *>(codeBytes_.data()), size)) {
      throw std::runtime_error(std::format("RayaPvBUw1 :: Cannot read file, {}", filePath.string()));
    }
  }

  void Tokens::tokenize()
  {
    // TODO not impl yet
  }

  TokenRef Tokens::tokenByPosition(const uint32_t position)
  {
    // TODO not impl yet
  }
  std::string Tokens::extractTokenText(const TokenRef &tokenRef)
  {
    // TODO not impl yet
  }

} // namespace lang