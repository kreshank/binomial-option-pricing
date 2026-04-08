#ifndef EXPRS_H
#define EXPRS_H

#include <common/bimap.hpp>
#include <memory>
#include <vector>
#include <string_view>

#define EXPR_TYPE_LIST(X) \
  X(Invalid)              \
  X(Number)           	  \
  X(Identifier)	          \
  X(Unary)	              \
  X(Binary)	              \
  X(Callable)	            \
  X(If)	                  \
  X(Index)	              \
  X(Range)	              \
  X(ListReduction)	      \
  X(RangeReduction)	      \
  X(Count)

enum class ExprType {
#define X(name) name,
  EXPR_TYPE_LIST(X)
#undef X
};

static constexpr auto ExprTypeBiMap = BiMap<ExprType, std::string_view>::make_const({
#define X(name) {ExprType::name, #name},
  EXPR_TYPE_LIST(X)
#undef X
});

#define REDUCE_OP_LIST(X) \
  X(Sum)                  \
  X(Prod)                 \
  X(Min)                  \
  X(Max)                  \
  X(Avg)                  \
  X(E)                    \
  X(Count)

enum class ReduceOp {
#define X(name) name,
  REDUCE_OP_LIST(X)
#undef X
};

static constexpr auto ReduceOpBiMap = BiMap<ReduceOp, std::string_view>::make_const({
#define X(name) {ReduceOp::name, #name},
  REDUCE_OP_LIST(X)
#undef X
});

#define CALL_OP_LIST(X) \
  X(Log)                \
  X(Exp)                \
  X(Sqrt)               \
  X(Square)             \
  X(Pow)                \
  X(Abs)                \
  X(Count)

enum class CallOp {
#define X(name) name,
  CALL_OP_LIST(X)
#undef X
};

static constexpr auto CallOpBiMap = BiMap<CallOp, std::string_view>::make_const({
#define X(name) {CallOp::name, #name},
  CALL_OP_LIST(X)
#undef X
});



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
    : Expr(ExprType::Identifier), 
      name(_name) 
  {}
};

struct UnaryExpr : Expr {
  std::string_view op;
  std::unique_ptr<Expr> obj;

  explicit UnaryExpr(std::string_view _op,
                     std::unique_ptr<Expr> _obj)
    : Expr(ExprType::Unary),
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
  std::unique_ptr<IdentifierExpr> op;
  std::vector<std::unique_ptr<Expr>> args;

  explicit CallExpr(std::unique_ptr<IdentifierExpr> _op,
                    std::vector<std::unique_ptr<Expr>> _args)
    : Expr(ExprType::Callable),
      op(std::move(_op)),
      args(std::move(_args))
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
  std::unique_ptr<IdentifierExpr> index;
  std::unique_ptr<RangeExpr> range;
  std::unique_ptr<Expr> body;

  explicit RangeReduceExpr(ReduceOp _op,
                           std::unique_ptr<IdentifierExpr> _index,
                           std::unique_ptr<RangeExpr> _range,
                           std::unique_ptr<Expr> _body)
    : Expr(ExprType::RangeReduction),
      op(_op),
      index(std::move(_index)),
      range(std::move(_range)),
      body(std::move(_body))
  {}
};

#endif
