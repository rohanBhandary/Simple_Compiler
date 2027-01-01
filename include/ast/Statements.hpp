#ifndef STATEMENTS_HPP
#define STATEMENTS_HPP

#include "ast/ASTNode.hpp"
#include <memory>

class PrintStmt : public Visitable<PrintStmt, Statement> {
public:
  std::unique_ptr<Expression> expr;

  PrintStmt(Token t, std::unique_ptr<Expression> expr)
      : Visitable(std::move(t)), expr(std::move(expr)) {}
};

class VarStmt : public Visitable<VarStmt, Statement> {
public:
  std::string name;
  DataType declaredType;
  std::unique_ptr<Expression> value;

  VarStmt(Token t, std::string n, DataType type, std::unique_ptr<Expression> v)
      : Visitable(std::move(t)), name(std::move(n)), declaredType(type),
        value(std::move(v)) {}
};

// TODO: Needs to change the AssignStmt
class AssignStmt : public Visitable<AssignStmt, Statement> {
public:
  std::unique_ptr<Identifier> identifier;
  std::unique_ptr<Expression> value;

  AssignStmt(Token t, std::unique_ptr<Identifier> id,
             std::unique_ptr<Expression> val)
      : Visitable(std::move(t)), identifier(std::move(id)),
        value(std::move(val)) {}
};

#endif
