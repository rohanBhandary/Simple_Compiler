#ifndef SCANNER_HPP
#define SCANNER_HPP

#include "DiagnosticEngine.hpp"
#include "token.hpp"
#include <cstddef>
#include <string>
#include <vector>

class Scanner {
private:
  DEngineSink &engine;
  std::string sourceCode;
  std::vector<Token> tokens;
  std::size_t start = 0;
  std::size_t current = 0;
  int line = 1;
  int column = 1;
  int startLine = 1;
  int startColumn = 1;

  bool isAtEnd() const;
  void scanToken();
  char advance();
  void addToken(TokenType type);
  void addToken(TokenType type, std::string literal);
  bool match(char expected);
  char peek() const;
  char peekNext() const;
  bool isDigit(char ch) const;
  bool isAlpha(char ch) const;
  bool isAlphaNumeric(char ch) const;
  void string();
  void number();
  void identifier();

public:
  Scanner(std::string sourceCode, DEngineSink &engine);
  std::vector<Token> generateTokens();
};

#endif
