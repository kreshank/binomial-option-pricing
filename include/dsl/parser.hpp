#ifndef PARSER_H
#define PARSER_H

#include <common/conversion.hpp>
#include <dsl/ast/ast.hpp>
#include <dsl/lexer/lexer.hpp>
#include <iostream>
#include <utility>

class Parser {
  using ExprPtr = std::unique_ptr<Expr>;
public:
  explicit Parser(const std::vector<Token>& _tokens, int _max_iter = 20) 
    : tokens(_tokens),
      max_iter(_max_iter)
  {}

  ExprPtr parse() {
    return parse_expr();
  }

private:
  ExprPtr parse_expr(int min_bp = 0) {
    ExprPtr left = parse_prefix();

    for (int d = 0; d < max_iter; d++) {
      Token op = peek();

      if (TokenType::End == op.t) {
        break;
      }

      TokenInfo const& info = TokenMetadata[static_cast<size_t>(op.t)];  

      if (info.is_postfix) { // postfix
        if (info.lbp < min_bp) {
          break;
        }
        left = parse_postfix(std::move(left));
        continue;
      }
      
      if (info.is_infix) {
        if (info.lbp < min_bp) { // infix
          break;
        }
        advance();
        ExprPtr right = parse_expr(info.rbp);
        left = infix_node(op, std::move(left), std::move(right));
        continue;
      }

      break;
    }

    return left; 
  }

  ExprPtr parse_prefix() {
    Token tok = advance();
    TokenInfo const& info = TokenMetadata[static_cast<size_t>(tok.t)];
    switch (tok.t) {
      case TokenType::Number:
        return std::make_unique<NumberExpr>(tok.str);
      case TokenType::Identifier:
        return std::make_unique<IdentifierExpr>(tok.str);
      case TokenType::Minus: 
        {
          ExprPtr right = parse_expr(info.lbp);
          return std::make_unique<UnaryExpr>(tok.str, std::move(right));
        }
      case TokenType::LParen:
        {
          ExprPtr inner = parse_expr();
          expect(TokenType::RParen);
          return inner;
        }
      default:
        throw std::runtime_error("Unrecognized expression.");
    } 
  }

  ExprPtr parse_postfix(ExprPtr left) {
    TokenInfo const& _comma_info = TokenMetadata[static_cast<size_t>(TokenType::Comma)];
    TokenInfo const& _dot_info = TokenMetadata[static_cast<size_t>(TokenType::DotDot)];
    if (left->t == ExprType::Identifier) {
      auto op = unique_ptr_cast<IdentifierExpr>(std::move(left));
      if (ReduceOpBiMap.contains(op->name)) { // Reduction Operations
        Token next_tok = advance();

        switch (next_tok.t) {
          case TokenType::LParen:
            {
              Token tok = expect(TokenType::Identifier);
              auto _index = std::make_unique<IdentifierExpr>(tok.str);
              expect(TokenType::Equal);
              ExprPtr _range = parse_expr(_comma_info.lbp);
              if (_range->t != ExprType::Range) {
                throw std::runtime_error("Syntax Error: invalid range!");
              }
              expect(TokenType::Comma);
              ExprPtr _body = parse_expr();
              expect(TokenType::RParen);

              return std::make_unique<RangeReduceExpr>(
                  ReduceOpBiMap.at(op->name),
                  std::move(_index),
                  unique_ptr_cast<RangeExpr>(std::move(_range)),
                  std::move(_body)
                );
            }
          case TokenType::LBrace:
            {
              std::vector<ExprPtr> _body;
              do {
                _body.push_back(parse_expr(_comma_info.lbp));
              } while (match(TokenType::Comma));
              expect(TokenType::RBrace);
              return std::make_unique<ListReduceExpr>(
                  ReduceOpBiMap.at(op->name),
                  std::move(_body)
                );
            }
          default:
            throw std::runtime_error("Syntax error: special identifiers must be followed by ListGroup or RangeReduction");
        }
      }
      else if (CallOpBiMap.contains(op->name)) { // Normal Function Call
        Token next_tok = advance();
        
        switch (next_tok.t) {
          case TokenType::LParen:
            {
              Token func_tok = expect(TokenType::Identifier);
              auto func = std::make_unique<IdentifierExpr>(func_tok.str);
              std::vector<ExprPtr> _args;
              do {
                _args.push_back(parse_expr(_comma_info.lbp));
              } while (match(TokenType::Comma));
              expect(TokenType::RParen);
            }
          case TokenType::LBrace:
            {

            }
          default:
            throw std::runtime_error("Syntax error: special functions must be followed by ListGroup or Arguments");
        }
      }
      else if (match(TokenType::LBrack)) {
        
      }
      else {
        throw std::runtime_error("Syntax error: unexpected returns.");
      }
    }
    return std::make_unique<Expr>(ExprType::Invalid);
  }

  ExprPtr infix_node(Token op,
                     ExprPtr left, 
                     ExprPtr right) {
    switch (op.t) {
      case TokenType::DotDot:
        return std::make_unique<RangeExpr>(std::move(left), std::move(right));
      default:
        return std::make_unique<BinaryExpr>(op.str, std::move(left), std::move(right));
    }
  }

  Token peek() {
    if (pos < tokens.size()) return tokens[pos];
    return Token{TokenType::Invalid, "Invalid"};
  }

  Token advance() {
    if (pos < tokens.size()) return tokens[pos++];
    return Token{TokenType::Invalid, "Invalid"};
  }

  /*
   * Returns if current token matches or not. Advances on match.
   */
  bool match(TokenType type) {
    if (peek().t == type) {
      advance();
      return true;
    }
    return false;
  }

  /* 
   * Expects `TokenType` and advances if found, throws otherwise
   * @param `type` is the expected type
   * @return consumed token
   */
  Token expect(TokenType type) {
    if (peek().t != type) {
      std::cerr << "Expected " << TokenTypeBiMap.at(type) << "\n";
      throw std::runtime_error("Unexpected token");
    }
    return advance();
  }

  const std::vector<Token>& tokens;
  size_t pos = 0;
  int max_iter{20};
};

#endif
