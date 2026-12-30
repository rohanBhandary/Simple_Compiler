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

class ASTNode;
class ProgramAST;

class Identifier;
class NumericLiteral;
class StringLiteral;
class BooleanLiteral;
class NilLiteral;
class BinaryExpr;
class UnaryExpr;
class PrintStmt;
class AssignStmt;

class ASTVisitor {
public:
  virtual ~ASTVisitor() = default;
  virtual void visit(ProgramAST &node) = 0;
  virtual void visit(Identifier &node) = 0;
  virtual void visit(NumericLiteral &node) = 0;
  virtual void visit(StringLiteral &node) = 0;
  virtual void visit(BooleanLiteral &node) = 0;
  virtual void visit(NilLiteral &node) = 0;
  virtual void visit(BinaryExpr &node) = 0;
  virtual void visit(UnaryExpr &node) = 0;
  virtual void visit(PrintStmt &node) = 0;
  virtual void visit(AssignStmt &node) = 0;
};

class ASTNode {
public:
  Token token;
  explicit ASTNode(Token t) : token(std::move(t)) {}
  virtual ~ASTNode() = default;
  virtual void accept(ASTVisitor &visitor) = 0;
};

class Statement : public ASTNode {
public:
  using ASTNode::ASTNode;
};

class Expression : public ASTNode {
public:
  using ASTNode::ASTNode;
};

template <class Derived, class Base> class Visitable : public Base {
public:
  using Base::Base;
  void accept(ASTVisitor &visitor) override {
    visitor.visit(static_cast<Derived &>(*this));
  }
};

class ProgramAST : public Visitable<ProgramAST, ASTNode> {
public:
  using Visitable::Visitable;
  std::vector<std::unique_ptr<Statement>> statements;

  void addStatement(std::unique_ptr<Statement> stmt) {
    if (stmt)
      statements.push_back(std::move(stmt));
  }
};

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

class ASTPrinter : public ASTVisitor {
private:
  int depth = 0;

  void line() { std::cout << std::string(depth * 2, ' '); }

  void child(ASTNode &node) {
    this->depth++;
    node.accept(*this);
    this->depth--;
  }

public:
  void visit(ProgramAST &node) override {
    line();
    std::cout << "ProgramAST\n";
    for (auto &s : node.statements)
      child(*s);
  }

  void visit(Identifier &node) override {
    line();
    std::cout << "Identifier(" + node.value + ")";
    std::cout << "\n";
  }

  void visit(NumericLiteral &node) override {
    line();
    std::cout << "NumericLiteral(" + std::to_string(node.value) + ")";
    std::cout << "\n";
  }

  void visit(StringLiteral &node) override {
    line();
    std::cout << "StringLiteral(" + node.value + ")";
    std::cout << "\n";
  }

  void visit(BooleanLiteral &node) override {
    line();
    std::cout << "BooleanLiteral(" + std::to_string(node.value) + ")";
    std::cout << "\n";
  }

  void visit(NilLiteral &node) override {
    line();
    std::cout << "NilLiteral(Nil)\n";
  }

  void visit(BinaryExpr &node) override {
    line();
    std::cout << "BinaryExpr(";
    switch (node.optype) {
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
    };
    // line(")");
    std::cout << ")\n";
    child(static_cast<ASTNode &>(*node.left));
    child(static_cast<ASTNode &>(*node.right));
  }

  void visit(UnaryExpr &node) override {
    line();
    std::cout << "UnaryExpr(";
    switch (node.optype) {
    case UnaryOperator::BANG:
      std::cout << "!";
      break;
    case UnaryOperator::MINUS:
      std::cout << "-";
      break;
    }
    std::cout << ")\n";
    child(static_cast<ASTNode &>(*node.operand));
  }

  void visit(PrintStmt &node) override {
    line();
    std::cout << "PrintStmt(";
    child(static_cast<ASTNode &>(*node.expr));
    std::cout << ")";
  }

  void visit(AssignStmt &node) override {
    line();
    std::cout << "AssignStmt(\n";
    child(static_cast<ASTNode &>(*node.identifier));
    child(static_cast<ASTNode &>(*node.value));
    line();
    std::cout << ")\n";
  }
};

#endif
