#ifndef PROGRAM_HPP
#define PROGRAM_HPP

#include "ASTNode.hpp"
#include <memory>
#include <vector>

class ProgramAST : public Visitable<ProgramAST, ASTNode> {
public:
  using Visitable::Visitable;
  std::vector<std::unique_ptr<Statement>> statements;

  void addStatement(std::unique_ptr<Statement> stmt) {
    if (stmt)
      statements.push_back(std::move(stmt));
  }
};

#endif
