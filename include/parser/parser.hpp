#ifndef PARSER_HPP
#define PARSER_HPP

#include "DiagnosticEngine.hpp"
#include "ast/ASTNode.hpp"
#include "ast/Program.hpp"
#include "lexer/token.hpp"
#include <cstddef>
#include <utility>

class Parser {
private:
  std::vector<Token> tokens;
  DEngineSink &engine;
  std::size_t pos = 0;

public:
  Parser(std::vector<Token> tks, DEngineSink &engine);
  std::unique_ptr<ProgramAST> parse();
  std::unique_ptr<Statement> parseStmt();
  std::unique_ptr<Statement> parsePrintStmt();
  std::unique_ptr<Expression> parsePrimary();
  std::unique_ptr<Expression> parseExpr(int min_bp);
  std::unique_ptr<Statement> parseAssignStmt();
  std::unique_ptr<Statement> parseShortHandNot();
  std::unique_ptr<Statement> parseVarStmt();

  int prefix_binding_power(TokenType type) const;
  std::pair<int, int> infix_binding_power(TokenType type) const;
  Token current() const;
  Token advance();
  bool isEOF() const;
  Token expect(TokenType type, const std::string &msg);
  Token consume();
  Token peekNext() const;
  DataType parseType();
  bool isUnaryOperator(TokenType type) const;
  bool isDataType(TokenType type) const;
  bool isBinaryOperator(TokenType type) const;
  void synchronize();
};

#endif
