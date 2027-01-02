#ifndef ASTPRINTER_HPP
#define ASTPRINTER_HPP

#include "ast/ASTNode.hpp"
#include "ast/ASTVisitor.hpp"
#include "ast/Expressions.hpp"
#include "ast/Program.hpp"
#include "ast/Statements.hpp"
#include <iostream>
#include <string>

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
    std::cout << "PrintStmt(\n";
    child(static_cast<ASTNode &>(*node.expr));
    line();
    std::cout << ")\n";
  }

  void visit(VarStmt &node) override {
    line();
    std::cout << "VarStmt(" + node.name + ")\n";
    if (node.value != nullptr) {
      child(*node.value);
    } else {
      this->depth++;
      line();
      std::cout << "(Undefined)\n";
      this->depth--;
    }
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
