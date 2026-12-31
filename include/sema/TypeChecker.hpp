#include "SymbolTable.hpp"
#include "ast/ASTNode.hpp"
#include "ast/ASTVisitor.hpp"
#include "ast/Program.hpp"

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
};
