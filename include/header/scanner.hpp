#ifndef SCANNER_H
#define SCANNER_H
#include <vector>

#include "DiagonisticEngine.hpp"
#include "token.hpp"

class Scanner {
public:
  DEngineSink &engine;
  std::string sourceCode;
  std::vector<Token> tokens;
  int start = 0;
  int current = 0;
  int line = 1;
  int column = 1;
  int startColumn = 1;

  Scanner(std::string sourceCode, DEngineSink &engine);
  std::vector<Token> generateTokens();
  bool isAtEnd();
  void scanToken();
  char advance();
  void addToken(TokenType type);
  void addToken(TokenType type, std::string literal);
  bool match(char expected);
  char peek();
  void incCol();
  char peekNext();
  bool isDigit(char);
  void string();
  void number();
  void identifier();
};

#endif
