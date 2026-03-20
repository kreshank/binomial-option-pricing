#ifndef LEXER_H
#define LEXER_H

#include "tokens.hpp"
#include <string>
#include <cctype>

class Lexer {
public:
  explicit Lexer(const std::string& input_) : input(input_) {
    pos = 0; 
  }

  Token next() {
    skipWhitespace();

    char c = peek();

    if (c == '\0') return {TokenType::End, ""};
    if (std::isdigit(c)) return number();
    if (std::isalpha(c)) return identifier();
    
    return symbol();
  }

private:
  std::string input;
  size_t pos{};

  char peek() const {
    if (pos >= input.size()) return '\0';
    return input[pos];
  };

  char peekNext() const {
    if (pos + 1 >= input.size()) return '\0';
    return input[pos + 1];
  }

  char advance() {
    if (pos >= input.size()) return '\0';
    return input[pos++];
  }
  
  void skipWhitespace() {
    while (std::isspace(peek())) advance();
  }

  Token number() {
    size_t start = pos;
    advance();
    while (std::isdigit(peek())) advance();
    if (peek() == '.' && peekNext() != '.') {
      advance();
      while (std::isdigit(peek())) advance();
    }
    size_t len = pos - start;
    return {TokenType::Number, std::string_view(input.data() + start, len)};
  }

  Token identifier() {
    size_t start = pos;
    advance();  
    while (std::isalpha(peek())) advance();
    size_t len = pos - start;
    return {TokenType::Identifier, std::string_view(input.data() + start, len)};
  }

  Token symbol() {
    size_t start = pos;

    for (const auto& op : OPs) {
      size_t len = op.str.size();
      if (pos + len <= input.size() && 
          std::string_view(input.data() + pos, len) == op.str) { 
        pos += len;
        return {op.t, std::string_view(input.data() + start, len)};
      }
    }

    advance();
    return {TokenType::Invalid, std::string_view(input.data() + pos - 1, 1)};
  }
};

#endif
