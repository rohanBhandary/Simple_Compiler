#ifndef TOKEN_H
#define TOKEN_H
#include <map>
#include <string>

enum class TokenType {
  // Single character tokens
  LEFT_PAREN,
  RIGHT_PAREN,
  LEFT_BRACE,
  RIGHT_BRACE,
  COMMA,
  DOT,
  MINUS,
  PLUS,
  SEMICOLON,
  SLASH,
  STAR,

  // One or two character tokens
  BANG,
  BANG_EQUAL,
  EQUAL,
  EQUAL_EQUAL,
  GREATER,
  GREATER_EQUAL,
  LESS,
  LESS_EQUAL,

  // Literals
  IDENTIFIER,
  STRING,
  NUMBER,

  // Keywords
  AND,
  OR,
  CLASS,
  ELSE,
  FUN,
  FOR,
  IF,
  NIL,
  FALSE,
  PRINT,
  RETURN,
  SUPER,
  THIS,
  TRUE,
  VAR,
  WHILE,

  _EOF
};

extern std::map<TokenType, std::string> enumToStr;
extern std::map<std::string, TokenType> keywords;

class Token {
public:
  TokenType type;
  std::string lexeme;
  std::string literal;
  int line;
  int column;

  Token() = default;
  Token(TokenType type, std::string lexeme, std::string literal, int line, int column);
  std::string toString();
};

#endif
