#ifndef AST_H
#define AST_H
#include <dsl/ast/exprs.hpp>

struct AST {
  std::unique_ptr<Expr> root;
};

#endif
