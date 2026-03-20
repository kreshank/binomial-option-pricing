#ifndef EXPRS_H
#define EXPRS_H

#include <memory>
#include <vector>
#include <string_view>

enum class ExprType {
  Number,
  Identifier,
  Unary,
  Binary,
  Callable,
  If,
  Index,
  Range,
  ListReduction,
  RangeReduction,
};

enum class ReduceOp {
  Sum,
  Prod,
  Min,
  Max,
  Avg,
  E,
};

struct Expr {
  ExprType t;

  Expr(ExprType _t)
    : t(_t) {}
  virtual ~Expr() = default;
};

struct NumberExpr : Expr {
  std::string_view lexeme;
  
  explicit NumberExpr(std::string_view _lexeme)
    : Expr(ExprType::Number), 
      lexeme(_lexeme) 
  {}
};

struct IdentifierExpr : Expr {
  std::string_view name;

  explicit IdentifierExpr(std::string_view _name)
    : Expr(ExprType::Number), 
      name(_name) 
  {}
};

struct UnaryExpr : Expr {
  std::string_view op;
  std::unique_ptr<Expr> obj;

  explicit UnaryExpr(std::string_view _op,
                     std::unique_ptr<Expr> _obj)
    : Expr(ExprType::Number),
      op(std::move(_op)), 
      obj(std::move(_obj)) 
  {}
};

struct BinaryExpr : Expr {
  std::string_view op;
  std::unique_ptr<Expr> left;
  std::unique_ptr<Expr> right;

  explicit BinaryExpr(std::string_view _op, 
                      std::unique_ptr<Expr> l, 
                      std::unique_ptr<Expr> r) 
    : Expr(ExprType::Binary),
      op(std::move(_op)), 
      left(std::move(l)), 
      right(std::move(r)) 
  {}
};

struct CallExpr : Expr {
  std::string_view op;
  std::unique_ptr<Expr> arg;

  explicit CallExpr(std::string_view _op,
                    std::unique_ptr<Expr> _arg)
    : Expr(ExprType::Callable),
      op(std::move(_op)),
      arg(std::move(_arg))
  {}
};

struct IfExpr : Expr {
  std::unique_ptr<Expr> cond;
  std::unique_ptr<Expr> truthy;
  std::unique_ptr<Expr> falsy;

  explicit IfExpr(std::unique_ptr<Expr> _cond,
                  std::unique_ptr<Expr> _truthy,
                  std::unique_ptr<Expr> _falsy)
    : Expr(ExprType::If),
      cond(std::move(_cond)),
      truthy(std::move(_truthy)),
      falsy(std::move(_falsy))
  {}
};

struct IndexExpr : Expr {
  std::unique_ptr<Expr> vec;
  std::unique_ptr<Expr> idx;

  explicit IndexExpr(std::unique_ptr<Expr> _vec,
                     std::unique_ptr<Expr> _idx)
    : Expr(ExprType::Index),
      vec(std::move(_vec)),
      idx(std::move(_idx))
  {}
};

struct RangeExpr : Expr {
  std::unique_ptr<Expr> start;
  std::unique_ptr<Expr> end;

  explicit RangeExpr(std::unique_ptr<Expr> _start,
                     std::unique_ptr<Expr> _end)
    : Expr(ExprType::Range),
      start(std::move(_start)),
      end(std::move(_end))
  {}
};

struct ListReduceExpr : Expr {
  ReduceOp op;
  std::vector<std::unique_ptr<Expr>> body;

  explicit ListReduceExpr(ReduceOp _op,
                          std::vector<std::unique_ptr<Expr>> _body)
    : Expr(ExprType::ListReduction),
      op(_op),
      body(std::move(_body))
  {}
};

struct RangeReduceExpr : Expr {
  ReduceOp op;
  std::unique_ptr<IdentifierExpr> var;
  std::unique_ptr<RangeExpr> range;
  std::unique_ptr<Expr> body;

  explicit RangeReduceExpr(ReduceOp _op,
                           std::unique_ptr<IdentifierExpr> _var,
                           std::unique_ptr<RangeExpr> _range,
                           std::unique_ptr<Expr> _body)
    : Expr(ExprType::RangeReduction),
      op(_op),
      var(std::move(_var)),
      range(std::move(_range)),
      body(std::move(_body))
  {}
};

#endif
