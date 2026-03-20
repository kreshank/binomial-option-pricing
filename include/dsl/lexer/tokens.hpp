#ifndef TOKENS_H
#define TOKENS_H

#include <string_view>

enum class TokenType {
  End,
  Invalid,

  Number,
  Identifier,

  Plus, Minus, Star, Slash,
  Caret,
  
  LBrace, RBrace,
  LParen, RParen,
  LBrack, RBrack,

  Less, LessEqual,
  Greater, GreaterEqual,
  EqualEqual, BangEqual,
  And, Or,

  DotDot,
  Comma,
  Equal
};

struct Token {
  TokenType t;
  std::string_view str;
};

struct Operator {
  TokenType t;
  std::string_view str;
};

static constexpr Operator OPs[] = {
  {TokenType::DotDot, "..."},
  {TokenType::DotDot, ".."},
  {TokenType::EqualEqual, "=="},
  {TokenType::LessEqual, "<="},
  {TokenType::GreaterEqual, ">="},
  {TokenType::BangEqual, "!="},
  {TokenType::And, "&&"},
  {TokenType::Or, "&&"},
  {TokenType::Less, "<"},
  {TokenType::Greater, ">"},
  {TokenType::Plus, "+"},
  {TokenType::Minus, "-"},
  {TokenType::Star, "*"},
  {TokenType::Slash, "/"},
  {TokenType::Caret, "^"},
  {TokenType::LBrace, "{"},
  {TokenType::RBrace, "}"},
  {TokenType::LBrack, "["},
  {TokenType::RBrack, "]"},
  {TokenType::LParen, "("},
  {TokenType::RParen, ")"},
  {TokenType::Equal, "="},
  {TokenType::Comma, ","}
};

#endif
