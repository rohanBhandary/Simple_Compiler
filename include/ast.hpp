#ifndef AST_HPP
#define AST_HPP

#include "token.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class BinaryOperator {
  PLUS,
  MINUS,
  STAR,
  SLASH,
  GREATER,
  GREATER_EQUAL,
  LESS_EQUAL,
  LESS,
  EQUAL_EQUAL,
  BANG_EQUAL
};

enum class UnaryOperator { BANG, MINUS };
enum class DataType { Int, Str, Bool };

inline void printSpaces(int depth) {
  for (int i = 0; i < depth; i++) {
    std::cout << " ";
  }
}

class Statement {
public:
  Token token;
  explicit Statement(Token t) : token(std::move(t)) {}
  virtual ~Statement() = default;
  virtual void print(int depth = 0) const = 0;
};

class Expression : public Statement {
public:
  explicit Expression(Token t) : Statement(std::move(t)) {}
  ~Expression() override = default;
};

class NumericLiteral : public Expression {
private:
  float value;

public:
  NumericLiteral(Token t, float val) : Expression(std::move(t)), value(val) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "Number(" << this->value << ")\n";
  }
};

class StringLiteral : public Expression {
private:
  std::string value;

public:
  StringLiteral(Token t, std::string val)
      : Expression(std::move(t)), value(std::move(val)) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "String(" << this->value << ")\n";
  }
};

class BooleanLiteral : public Expression {
private:
  bool value;

public:
  BooleanLiteral(Token t, bool val)
      : Expression(std::move(t)), value(std::move(val)) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "Boolean(";
    std::cout << (this->value ? "true" : "false");
    std::cout << ")\n";
  }
};

class NilLiteral : public Expression {
public:
  NilLiteral(Token t) : Expression(std::move(t)) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "Nil\n";
  }
};

class Identifier : public Expression {
private:
  std::string value;
  DataType dtype;

public:
  Identifier(Token t, std::string val, DataType datatype)
      : Expression(std::move(t)), value(std::move(val)), dtype(datatype) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "identifier(" << this->value << ")\n";
  }
};

class UnaryExpr : public Expression {
private:
  std::unique_ptr<Expression> operand;
  UnaryOperator optype;

public:
  UnaryExpr(Token t, std::unique_ptr<Expression> expr, UnaryOperator op)
      : Expression(std::move(t)), operand(std::move(expr)), optype(op) {}

  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "Unary(";
    switch (optype) {
    case UnaryOperator::BANG:
      std::cout << "!";
      break;
    case UnaryOperator::MINUS:
      std::cout << "-";
      break;
    }
    std::cout << ")\n";

    operand->print(depth + 1);
  }
};

class BinaryExpr : public Expression {
private:
  std::unique_ptr<Expression> left;
  std::unique_ptr<Expression> right;
  BinaryOperator optype;

public:
  BinaryExpr(Token t, std::unique_ptr<Expression> exprl,
             std::unique_ptr<Expression> exprr, BinaryOperator op)
      : Expression(std::move(t)), left(std::move(exprl)),
        right(std::move(exprr)), optype(op) {}

  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "Binary(";
    switch (optype) {
    case BinaryOperator::PLUS:
      std::cout << "+";
      break;
    case BinaryOperator::MINUS:
      std::cout << "-";
      break;
    case BinaryOperator::STAR:
      std::cout << "*";
      break;
    case BinaryOperator::SLASH:
      std::cout << "/";
      break;
    case BinaryOperator::GREATER:
      std::cout << ">";
      break;
    case BinaryOperator::GREATER_EQUAL:
      std::cout << ">=";
      break;
    case BinaryOperator::LESS:
      std::cout << "<";
      break;
    case BinaryOperator::LESS_EQUAL:
      std::cout << "<=";
      break;
    case BinaryOperator::EQUAL_EQUAL:
      std::cout << "==";
      break;
    case BinaryOperator::BANG_EQUAL:
      std::cout << "!=";
      break;
    }
    std::cout << ")\n";

    left->print(depth + 1);
    right->print(depth + 1);
  }
};

class PrintStmt : public Statement {
private:
  std::unique_ptr<Expression> expr;

public:
  PrintStmt(Token t, std::unique_ptr<Expression> expr)
      : Statement(t), expr(std::move(expr)) {}
  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "PrintStmt\n";
    expr->print(depth + 1);
  }
};

class AssignStmt : public Statement {
private:
  std::unique_ptr<Identifier> identifier;
  std::unique_ptr<Expression> value; // may be null for uninitialized `var x;`

public:
  AssignStmt(Token t, std::unique_ptr<Identifier> id,
             std::unique_ptr<Expression> val)
      : Statement(std::move(t)), identifier(std::move(id)),
        value(std::move(val)) {}

  void print(int depth = 0) const override {
    printSpaces(depth);
    std::cout << "AssignStmt\n";

    identifier->print(depth + 1);
    if (value) {
      value->print(depth + 1);
    }
  }
};

class ProgramAst {
private:
  std::vector<std::unique_ptr<Statement>> statements;

public:
  void addStatement(std::unique_ptr<Statement> stmt) {
    this->statements.push_back(std::move(stmt));
  }

  void print() const {
    printSpaces(0);
    std::cout << "ProgramAst\n";

    for (const auto &stmt : statements) {
      stmt->print(1);
    }
  }
};

#endif
