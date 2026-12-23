#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "token.hpp"

enum class BinaryOperator {
  PLUS,
  MINUS,
  STAR,
  SLASH,
  GREATER,
  GREATER_EQUAL,
  LESS_EQUAL,
  LESS
};

static void printSpaces(int depth) {
  for (int i = 0; i < depth; i++) {
    std::cout << " ";
  }
}

class Statement {
public:
  Token token;
  Statement(Token t) : token(t) {}
  virtual ~Statement() = default;
  virtual void print(int depth) = 0;
};

class Expression : public Statement {
public:
  Expression(Token t) : Statement(t) {}
  virtual ~Expression() = default;
};

class NumericLiteral : public Expression {
private:
  float value;

public:
  NumericLiteral(Token t, float val) : Expression(t), value(val) {}
  void print(int depth = 0) override {
    printSpaces(depth);
    std::cout << "Number(" << this->value << ")\n";
  }
};

class StringLiteral : public Expression {
private:
  std::string value;

public:
  StringLiteral(Token t, std::string val) : Expression(t), value(val) {}
  void print(int depth = 0) override {
    printSpaces(depth);
    std::cout << "String(" << this->value << ")\n";
  }
};

class Identifier : public Expression {
private:
  std::string value;

public:
  Identifier(Token t, std::string val) : Expression(t), value(val) {}
  void print(int depth = 0) override {
    printSpaces(depth);
    std::cout << "identifier(" << this->value << ")\n";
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
      : Expression(t), left(std::move(exprl)), right(std::move(exprr)), optype(op) {}
  void print(int depth = 0) override {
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
    default:
      std::cerr << "BinaryExpr not handled operator" << std::endl;
      exit(EXIT_FAILURE);
    }

    std::cout << ")\n";

    left->print(depth + 1);
    right->print(depth + 1);
  }
};

class AssignStmt : public Statement {
private:
  std::unique_ptr<Identifier> identifier;
  std::unique_ptr<Expression> value;

public:
  AssignStmt(Token t, std::unique_ptr<Identifier> id, std::unique_ptr<Expression> val)
      : Statement(t), identifier(std::move(id)), value(std::move(val)) {}

  void print(int depth = 0) override {
    printSpaces(depth);
    std::cout << "AssignStmt\n";

    identifier->print(depth + 1);
    value->print(depth + 1);
  }
};

class ProgramAst {
private:
  std::vector<std::unique_ptr<Statement>> statements;

public:
  void addStatement(std::unique_ptr<Statement> stmt) {
    this->statements.push_back(std::move(stmt));
  }

  void print() {
    std::unique_ptr<Statement> stmt;
    printSpaces(0);
    std::cout << "ProgramAst\n";

    for (const auto &stmt : statements) {
      stmt->print(1);
    }
  }
};
