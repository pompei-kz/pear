//
// Created by pompei on 2026-06-27.
//

#pragma once
#include "lang/TokenRef.h"
#include "lang/Tokens.h"

#include <functional>
#include <vector>

std::vector<std::vector<lang::TokenRef>> split_NL_OpSemicolon(const std::vector<lang::TokenRef> &tokenRefList);

std::vector<std::vector<lang::TokenRef>> split_OpComma(const std::vector<lang::TokenRef> &tokenRefList);

std::vector<std::vector<lang::TokenRef>> split(const std::vector<lang::TokenRef>                 &tokenRefList,
                                               const std::function<bool(const lang::TokenRef &)> &isSeparator);

void printTokenSpan(const lang::Tokens *tokens, const std::span<const lang::TokenRef> &tokenRefSpan);

void splitFirst(const std::vector<lang::TokenRef>                 &source,        //
                const std::function<bool(const lang::TokenRef &)> &isSeparator,   //
                std::vector<lang::TokenRef>                       &out_before,    //
                lang::TokenRef                                    &out_colon,     //
                std::vector<lang::TokenRef>                       &out_afterColon //
);
