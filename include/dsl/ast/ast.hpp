#ifndef AST_H
#define AST_H

#include <dsl/ast/exprs.hpp>
#include <iostream>

struct AST {
  std::unique_ptr<Expr> root;

  AST() : root{nullptr} {}

   static void print_expr_tree(const Expr* expr, const std::string& prefix = "", bool is_last = true) {
    if (!expr) return;

    // Print the branch prefix for this node
    std::cout << prefix << (is_last ? "└── " : "├── ");

    switch (expr->t) {
      case ExprType::Number: 
        {
          auto e = static_cast<const NumberExpr*>(expr);
          std::cout << "Number(" << e->lexeme << ")\n";
          return;
        }
      case ExprType::Identifier: 
        {
          auto e = static_cast<const IdentifierExpr*>(expr);
          std::cout << "Identifier(" << e->name << ")\n";
          return;
        }
      case ExprType::Unary: 
        {
          auto e = static_cast<const UnaryExpr*>(expr);
          std::cout << "Unary(" << e->op << ")\n";
          print_expr_tree(e->obj.get(), prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      case ExprType::Binary: 
        {
          auto e = static_cast<const BinaryExpr*>(expr);
          std::cout << "Binary(" << e->op << ")\n";
          // Left child is not last, right child is last
          print_expr_tree(e->left.get(),  prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->right.get(), prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      case ExprType::Callable: 
        {
          auto e = static_cast<const CallExpr*>(expr);
          std::cout << "Call(" << e->op->name << ")\n";
          for (size_t i = 0; i < e->args.size(); ++i) {
            print_expr_tree(e->args[i].get(), prefix + (is_last ? "    " : "│   "), i == e->args.size() - 1);
          }
          return;
        }
      case ExprType::If: 
        {
          auto e = static_cast<const IfExpr*>(expr);
          std::cout << "If\n";
          print_expr_tree(e->cond.get(),   prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->truthy.get(), prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->falsy.get(),  prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      case ExprType::Index: 
        {
          auto e = static_cast<const IndexExpr*>(expr);
          std::cout << "Index\n";
          print_expr_tree(e->vec.get(), prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->idx.get(), prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      case ExprType::Range: 
        {
          auto e = static_cast<const RangeExpr*>(expr);
          std::cout << "Range\n";
          print_expr_tree(e->start.get(), prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->end.get(),   prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      case ExprType::ListReduction: 
        {
          auto e = static_cast<const ListReduceExpr*>(expr);
          std::cout << "ListReduce(" << ReduceOpBiMap.at(e->op) << ")\n";
          for (size_t i = 0; i < e->body.size(); ++i) {
            print_expr_tree(e->body[i].get(), prefix + (is_last ? "    " : "│   "), i == e->body.size() - 1);
          }
          return;
        }
      case ExprType::RangeReduction: 
        {
          auto e = static_cast<const RangeReduceExpr*>(expr);
          std::cout << "RangeReduce(" << ReduceOpBiMap.at(e->op) << ")\n";
          print_expr_tree(e->index.get(), prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->range.get(), prefix + (is_last ? "    " : "│   "), false);
          print_expr_tree(e->body.get(),  prefix + (is_last ? "    " : "│   "), true);
          return;
        }
      default:
        std::cout << "<unknown>\n";
        return;
    }
  } 
  
  static std::string to_string_expr(const Expr* expr) {
    if (!expr) return "";

    switch (expr->t) {
      case ExprType::Number: {
        auto e = static_cast<const NumberExpr*>(expr);
        return std::string(e->lexeme);
      }
      case ExprType::Identifier: {
        auto e = static_cast<const IdentifierExpr*>(expr);
        return std::string(e->name);
      }
      case ExprType::Unary: {
        auto e = static_cast<const UnaryExpr*>(expr);
        return std::string(e->op) + to_string_expr(e->obj.get());
      }
      case ExprType::Binary: {
        auto e = static_cast<const BinaryExpr*>(expr);
        return "("
          + to_string_expr(e->left.get())
          + " " + std::string(e->op) + " "
          + to_string_expr(e->right.get())
          + ")";
      }
      case ExprType::Callable: {
        auto e = static_cast<const CallExpr*>(expr);
        std::string result = std::string(e->op->name) + "(";
        for (size_t i = 0; i < e->args.size(); ++i) {
          result += to_string_expr(e->args[i].get());
          if (i + 1 < e->args.size()) result += ", ";
        }
        result += ")";
        return result;
      }
      case ExprType::If: {
        auto e = static_cast<const IfExpr*>(expr);
        return "if ("
          + to_string_expr(e->cond.get()) + ") "
          + to_string_expr(e->truthy.get())
          + " else "
          + to_string_expr(e->falsy.get());
      }
      case ExprType::Index: {
        auto e = static_cast<const IndexExpr*>(expr);
        return to_string_expr(e->vec.get())
          + "["
          + to_string_expr(e->idx.get())
          + "]";
      }
      case ExprType::Range: {
        auto e = static_cast<const RangeExpr*>(expr);
        return to_string_expr(e->start.get())
          + ".."
          + to_string_expr(e->end.get());
      }
      case ExprType::ListReduction: {
        auto e = static_cast<const ListReduceExpr*>(expr);
        std::string result = std::string(ReduceOpBiMap.at(e->op)) + "{";
        for (size_t i = 0; i < e->body.size(); ++i) {
          result += to_string_expr(e->body[i].get());
          if (i + 1 < e->body.size()) result += ", ";
        }
        result += "}";
        return result;
      }
      case ExprType::RangeReduction: {
        auto e = static_cast<const RangeReduceExpr*>(expr);
        return std::string(ReduceOpBiMap.at(e->op))
          + "(" + std::string(e->index->name) + "="
          + to_string_expr(e->range.get())
          + ", "
          + to_string_expr(e->body.get())
          + ")";
      }
      default:
        return "<unknown>";
    }
  }
};

#endif
