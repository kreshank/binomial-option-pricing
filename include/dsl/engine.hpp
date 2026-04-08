#ifndef ENGINE_H
#define ENGINE_H

#include <dsl/parser.hpp>
#include <dsl/lexer/lexer.hpp>
#include <vector>

template<typename T>
class EvalEngine {
public:
  bool pind;
  EvalEngine() {}
  EvalEngine(std::string payout) {
    this->payout = payout;
    
    compute_formula();

    pind = true;
  }
  
  std::vector<T> payouts(std::vector<std::vector<T>> S, T K) {
    std::vector<T> payoffs;
    auto last = S.rbegin();
    for (const auto& s : *last) {
      payoffs.push_back(std::max(s - K, T{0}));
    }
    return payoffs;
  }
private:
  std::string payout;
  AST compute_graph;
  
  void compute_formula() {
    Lexer lex(payout);
    std::vector<Token> toks;
    Token next_tok;
    std::cout << "\nTokenizer output: \n";
    do {
      next_tok = lex.next();
      std::cout << "[" << TokenTypeBiMap.at(next_tok.t) << "]"; 
      toks.push_back(next_tok);
    } while (next_tok.t != TokenType::End);
    std::cout << "\n\n";
    
    Parser par(toks);
    compute_graph.root = par.parse();
    std::cout << "Root type: " << ExprTypeBiMap.at(compute_graph.root->t) << "\n";
    AST::print_expr_tree(compute_graph.root.get());
    std::cout << "\nReconstructed Formula: " << AST::to_string_expr(compute_graph.root.get());
  }
};

#endif
