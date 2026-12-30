#ifndef ASTNode_HPP
#define ASTNode_HPP

#include "ASTVisitor.hpp"
#include "ast.hpp"
#include "lexer/token.hpp"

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
  DataType type = DataType::Unknown;
};

template <class Derived, class Base> class Visitable : public Base {
public:
  using Base::Base;
  void accept(ASTVisitor &visitor) override {
    visitor.visit(static_cast<Derived &>(*this));
  }
};

#endif
