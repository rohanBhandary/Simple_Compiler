#ifndef ASTVISITOR_HPP
#define ASTVISITOR_HPP

#include "fordec/declarations.hpp"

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
  virtual void visit(VarStmt &node) = 0;
  virtual void visit(AssignStmt &node) = 0;
};

#endif
