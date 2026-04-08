#ifndef TOKENS_H
#define TOKENS_H

#include <common/bimap.hpp>
#include <string_view>
#include <cstdint>
#include <array>

#define TOKEN_LIST(X)               \
  X(End)                            \
  X(Invalid)                        \
  X(Number)                         \
  X(Identifier)                     \
  X(Plus) X(Minus) X(Star) X(Slash) \
  X(Caret)                          \
  X(LBrace) X(RBrace)               \
  X(LParen) X(RParen)               \
  X(LBrack) X(RBrack)               \
  X(Less) X(LessEqual)              \
  X(Greater) X(GreaterEqual)        \
  X(EqualEqual) X(BangEqual)        \
  X(And) X(Or)                      \
  X(DotDot)                         \
  X(Comma)                          \
  X(Equal)                          \
  X(Count)

#define OPERATOR_LIST(X)  \
  X(DotDot, "...")        \
  X(DotDot, "..")         \
  X(EqualEqual, "==")     \
  X(LessEqual, "<=")      \
  X(GreaterEqual, ">=")   \
  X(BangEqual, "!=")      \
  X(And, "&&")            \
  X(Or, "||")             \
  X(Less, "<")            \
  X(Greater, ">")         \
  X(Plus, "+")            \
  X(Minus, "-")           \
  X(Star, "*")            \
  X(Slash, "/")           \
  X(Caret, "^")           \
  X(LBrace, "{")          \
  X(RBrace, "}")          \
  X(LBrack, "[")          \
  X(RBrack, "]")          \
  X(LParen, "(")          \
  X(RParen, ")")          \
  X(Equal, "=")           \
  X(Comma, ",")

#define TOKEN_METADATA_LIST(X)  	\
  X(Number, 0, 0, 1, 0, 0)        \
  X(Identifier, 0, 0, 1, 0, 0)    \
                                  \
  X(LBrace, 0, 0, 1, 0, 1)        \
  X(LBrack, 0, 0, 0, 0, 1)        \
  X(LParen, 0, 0, 0, 0, 1)        \
                                  \
  X(Equal, 0, 1, 0, 1, 0)       	\
                                  \
  X(Or, 1, 2, 0, 1, 0)          	\
  X(And, 2, 3, 0, 1, 0)         	\
  X(EqualEqual, 3, 4, 0, 1, 0)  	\
  X(BangEqual, 3, 4, 0, 1, 0)   	\
  X(Less, 4, 5, 0, 1, 0)        	\
  X(LessEqual, 4, 5, 0, 1, 0)   	\
  X(Greater, 4, 5, 0, 1, 0)     	\
  X(GreaterEqual, 4, 5, 0, 1, 0)	\
  X(DotDot, 5, 6, 0, 1, 0)      	\
  X(Plus, 6, 7, 0, 1, 0)        	\
  X(Minus, 6, 7, 1, 1, 0)       	\
  X(Star, 7, 8, 0, 1, 0)        	\
  X(Slash, 7, 8, 0, 1, 0)       	\
  X(Caret, 9, 8, 0, 1, 0)

enum class TokenType {
#define X(name) name,
  TOKEN_LIST(X)
#undef X
};

struct Token {
  TokenType t;
  std::string_view str;
};

struct Operator {
  TokenType t;
  std::string_view str;
};

static constexpr auto TokenTypeBiMap = BiMap<TokenType, std::string_view>::make_const({
#define X(name) {TokenType::name, #name},
  TOKEN_LIST(X)
#undef X
});

static constexpr auto OPs = std::array{
#define X(name, str) Operator{TokenType::name, str},
  OPERATOR_LIST(X)
#undef X
};

struct TokenInfo {
  uint8_t lbp;
  uint8_t rbp;
  bool is_prefix : 1;
  bool is_infix : 1;
  bool is_postfix : 1;
};

static constexpr auto TokenMetadata = [] {
  std::array<TokenInfo, static_cast<size_t>(TokenType::Count)> arr{};

  for (size_t i = 0; i < arr.size(); i++) {
    arr[i] = {0, 0, 0, 0, 0};
  }

#define X(name, l, r, pre, inf, post) \
  arr[static_cast<size_t>(TokenType::name)] = {l, r, pre, inf, post};
  TOKEN_METADATA_LIST(X)
#undef X

  return arr;
}();

#endif
