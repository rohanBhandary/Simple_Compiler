#include "lexer/scanner.hpp"
#include <cctype>
#include <utility>

Scanner::Scanner(std::string sourceCode, DEngineSink &engine)
    : engine(engine), sourceCode(std::move(sourceCode)) {}

bool Scanner::isAtEnd() const {
  return this->current >= this->sourceCode.length();
}

char Scanner::advance() {
  this->current++;
  return this->sourceCode[this->current - 1];
}

void Scanner::addToken(TokenType type, std::string literal) {
  std::string text =
      this->sourceCode.substr(this->start, this->current - this->start);
  this->tokens.emplace_back(type, std::move(text), std::move(literal),
                            this->startLine, this->startColumn);
}

void Scanner::addToken(TokenType type) { addToken(type, ""); }

bool Scanner::match(char expected) {
  if (isAtEnd())
    return false;
  if (this->sourceCode[this->current] != expected)
    return false;
  this->current++;
  this->column++;
  return true;
}

char Scanner::peek() const {
  if (isAtEnd())
    return '\0';
  return this->sourceCode[this->current];
}

char Scanner::peekNext() const {
  if (this->current + 1 >= this->sourceCode.length())
    return '\0';
  return this->sourceCode[this->current + 1];
}

std::vector<Token> Scanner::generateTokens() {
  while (!isAtEnd()) {
    scanToken();
  }
  this->tokens.emplace_back(TokenType::_EOF, "", "", this->line, this->column);
  return this->tokens;
}

void Scanner::string() {
  while (peek() != '"' && !isAtEnd()) {
    if (peek() == '\n') {
      this->line++;
      this->column = 0;
    }
    advance();
    this->column++;
  }

  if (isAtEnd()) {
    this->engine.report(std::make_unique<Error>(
        "Unterminated string", DiagnosticLvl::ERROR, Stages::SCANNER,
        this->startLine, this->startColumn));
    return;
  }

  // Consume the closing '"'
  advance();
  this->column++;

  std::string value =
      this->sourceCode.substr(this->start + 1, this->current - this->start - 2);
  addToken(TokenType::STRING, std::move(value));
}

bool Scanner::isDigit(char ch) const { return ch >= '0' && ch <= '9'; }

bool Scanner::isAlpha(char ch) const {
  return std::isalpha(static_cast<unsigned char>(ch)) != 0 || ch == '_';
}

bool Scanner::isAlphaNumeric(char ch) const {
  return isAlpha(ch) || isDigit(ch);
}

void Scanner::number() {
  while (isDigit(peek())) {
    advance();
    this->column++;
  }

  if (peek() == '.' && isDigit(peekNext())) {
    advance();
    this->column++;
    while (isDigit(peek())) {
      advance();
      this->column++;
    }
  }

  std::string value =
      this->sourceCode.substr(this->start, this->current - this->start);
  addToken(TokenType::NUMBER, std::move(value));
}

void Scanner::identifier() {
  while (isAlphaNumeric(peek())) {
    advance();
    this->column++;
  }

  std::string text =
      this->sourceCode.substr(this->start, this->current - this->start);
  auto it = keywords.find(text);
  TokenType type = (it != keywords.end()) ? it->second : TokenType::IDENTIFIER;

  addToken(type);
}

void Scanner::scanToken() {
  this->start = this->current;
  this->startLine = this->line;
  this->startColumn = this->column;
  char ch = advance();
  this->column++;

  switch (ch) {
  case '(':
    addToken(TokenType::LEFT_PAREN);
    break;
  case ')':
    addToken(TokenType::RIGHT_PAREN);
    break;
  case '{':
    addToken(TokenType::LEFT_BRACE);
    break;
  case '}':
    addToken(TokenType::RIGHT_BRACE);
    break;
  case ',':
    addToken(TokenType::COMMA);
    break;
  case '.':
    addToken(TokenType::DOT);
    break;
  case '-':
    addToken(match('-') ? TokenType::MINUS_MINUS : TokenType::MINUS);
    break;
  case '+':
    addToken(match('+') ? TokenType::PLUS_PLUS : TokenType::PLUS);
    break;
  case ';':
    addToken(TokenType::SEMICOLON);
    break;
  case '*':
    addToken(TokenType::STAR);
    break;
  case ':':
    addToken(TokenType::COLON);
    break;
  case '!':
    addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
    break;
  case '=':
    addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
    break;
  case '<':
    addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
    break;
  case '>':
    addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
    break;
  case '/':
    if (match('/')) {
      while (peek() != '\n' && !isAtEnd()) {
        advance();
        this->column++;
      }
    } else {
      addToken(TokenType::SLASH);
    }
    break;
  case ' ':
  case '\r':
  case '\t':
    break;
  case '\n':
    this->line++;
    this->column = 1;
    break;
  case '"':
    string();
    break;
  default:
    if (isDigit(ch)) {
      number();
    } else if (isAlpha(ch)) {
      identifier();
    } else {
      this->engine.report(std::make_unique<Error>(
          std::string("Unrecognizable token '") + ch + "'",
          DiagnosticLvl::ERROR, Stages::SCANNER, this->startLine,
          this->startColumn));
    }
    break;
  }
}
