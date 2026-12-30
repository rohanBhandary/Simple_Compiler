#ifndef EXPRESSIONS_HPP
#define EXPRESSIONS_HPP

#include "ASTNode.hpp"
#include "lexer/token.hpp"
#include <memory>

class NumericLiteral : public Visitable<NumericLiteral, Expression> {
public:
  float value;
  NumericLiteral(Token t, float val) : Visitable(std::move(t)), value(val) {}
};

class StringLiteral : public Visitable<StringLiteral, Expression> {
public:
  std::string value;
  StringLiteral(Token t, std::string val)
      : Visitable(std::move(t)), value(val) {}
};

class BooleanLiteral : public Visitable<BooleanLiteral, Expression> {
public:
  bool value;
  BooleanLiteral(Token t, bool val) : Visitable(std::move(t)), value(val) {}
};

class NilLiteral : public Visitable<NilLiteral, Expression> {
public:
  NilLiteral(Token t) : Visitable(std::move(t)) {}
};

class Identifier : public Visitable<Identifier, Expression> {
public:
  std::string value;
  DataType type;
  Identifier(Token t, std::string lexeme, DataType type)
      : Visitable(std::move(t)), value(lexeme), type(type) {}
};

class UnaryExpr : public Visitable<UnaryExpr, Expression> {
public:
  std::unique_ptr<Expression> operand;
  UnaryOperator optype;

  UnaryExpr(Token t, std::unique_ptr<Expression> expr, UnaryOperator op)
      : Visitable(std::move(t)), operand(std::move(expr)), optype(op) {}
};

class BinaryExpr : public Visitable<BinaryExpr, Expression> {
public:
  std::unique_ptr<Expression> left, right;
  BinaryOperator optype;

  BinaryExpr(Token t, std::unique_ptr<Expression> exprl,
             std::unique_ptr<Expression> exprr, BinaryOperator op)
      : Visitable(std::move(t)), left(std::move(exprl)),
        right(std::move(exprr)), optype(op) {}
};

#endif
