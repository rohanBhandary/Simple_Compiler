#ifndef TYPECHECKER_HPP
#define TYPECHECKER_HPP

#include "SymbolTable.hpp"
#include "ast.hpp"
#include "ast/ASTNode.hpp"
#include "ast/ASTVisitor.hpp"
#include "ast/Expressions.hpp"
#include "ast/Program.hpp"
#include "ast/Statements.hpp"

class TypeChecker : public ASTVisitor {
  SymbolTable symbols;

  void error(const ASTNode &node, const std::string &msg) {
    errors.push_back("Near" + node.token.lexeme + ":" + msg);
  }

  DataType check(Expression &expr) {
    expr.accept(*this);
    return expr.type;
  }

public:
  std::vector<std::string> errors;

  void visit(ProgramAST &node) override {
    for (auto &s : node.statements)
      s->accept(*this);
  }

  void visit(Identifier &node) override {
    if (const DataType *t = symbols.lookup(node.value)) {
      node.type = *t;
    } else {
      error(node, "Identifier " + node.value + " is not declared");
    }
  }

  void visit(VarStmt &node) override {
    DataType value_type;
    if (!node.value) {
      value_type = DataType::Unknown;
    } else {
      value_type = check(*node.value);
    }

    if (value_type != DataType::Unknown && value_type != node.declaredType) {
      error(node, "Value does not match the declaredType");
    }

    if (!symbols.declare(node.name, node.declaredType)) {
      error(node, "'" + node.name + "' is already declared");
    }
  }

  void visit(AssignStmt &node) override {
    const DataType *id_type = symbols.lookup(node.identifier->value);
    if (!id_type) {
      error(node, "Undeclared Variable");
    }

    if (*id_type != node.value->type) {
      error(node, "DataType do not match");
    }
  }
  void visit(PrintStmt &node) override {}
  void visit(NumericLiteral &node) override { node.type = DataType::Int; }
  void visit(StringLiteral &node) override { node.type = DataType::Str; }
  void visit(BooleanLiteral &node) override { node.type = DataType::Bool; }
  void visit(NilLiteral &node) override {}
  void visit(BinaryExpr &node) override {
    DataType left_type = check(*node.left);
    DataType right_type = check(*node.right);
    BinaryOperator op = node.optype;

    if (left_type == DataType::Bool || right_type == DataType::Bool) {
      error(node, "Unexpected operation with Bool Datatype");
    } else if (left_type == DataType::Str && right_type == DataType::Int) {
      error(node, "Unexpected operation with String and Integer Datatype");
    } else if (right_type == DataType::Str && left_type == DataType::Int) {
      error(node, "Unexpected operation with Integer and String Datatype");
    }

    if (op == BinaryOperator::BANG_EQUAL || op == BinaryOperator::EQUAL_EQUAL ||
        op == BinaryOperator::GREATER_EQUAL || op == BinaryOperator::GREATER ||
        op == BinaryOperator::LESS || op == BinaryOperator::LESS_EQUAL) {
      node.type = DataType::Bool;
    } else if (left_type == DataType::Int) {
      node.type = DataType::Int;
    } else if (left_type == DataType::Str) {
      node.type = DataType::Str;
    }
  }
  void visit(UnaryExpr &node) override {
    DataType id_type = check(*node.operand);
    UnaryOperator op_type = node.optype;
    if (op_type == UnaryOperator::MINUS && id_type != DataType::Int) {
      error(node, "Unary operation is not supported");
    }
    // NOTE: Should do something about BANG UNARY OPERATOR
  }
};

#endif
