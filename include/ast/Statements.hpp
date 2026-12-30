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
