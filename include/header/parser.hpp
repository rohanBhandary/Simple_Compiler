#ifndef PARSER_H
#define PARSER_H

#include "DiagonisticEngine.hpp"
#include "ast.hpp"
#include "token.hpp"
#include <utility>
#include <vector>

class Parser {
private:
  std::vector<Token> tokens;
  DEngineSink &engine;
  int pos = 0;

public:
  Parser(std::vector<Token>, DEngineSink &engine);
  std::unique_ptr<ProgramAst> parse();
  std::unique_ptr<Statement> parseStmt();
  std::unique_ptr<Expression> parsePrimary();
  std::unique_ptr<Expression> parseExpr(int);
  std::unique_ptr<Expression> parseBinaryExpr();
  std::unique_ptr<Statement> parseAssignStmt();

  std::pair<int, int> infix_binding_power(std::string);
  Token current();
  Token advance();
  bool isEOF();
  Token expect(TokenType, std::string);
  Token consume();
  Token peekNext();
  bool isBinaryOperator(TokenType);
  void synchronize();
};

#endif
