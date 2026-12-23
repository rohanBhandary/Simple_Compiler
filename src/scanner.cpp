#include "../include/header/scanner.hpp"
#include "../include/header/DiagonisticEngine.hpp"
#include "../include/header/token.hpp"

Scanner::Scanner(std::string sourceCode, DEngineSink &engine)
    : sourceCode(sourceCode), engine(engine) {}

bool Scanner::isAtEnd() {
  return this->current > this->sourceCode.length() - 1;
}

char Scanner::advance() {
  this->current++;
  return sourceCode[current - 1];
}

void Scanner::addToken(TokenType type, std::string literal) {
  std::string text =
      this->sourceCode.substr(this->start, this->current - this->start);
  this->tokens.push_back(
      Token(type, text, literal, this->line, this->startColumn));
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

char Scanner::peek() {
  if (isAtEnd())
    return '\0';
  return this->sourceCode[this->current];
}

std::vector<Token> Scanner::generateTokens() {
  while (!isAtEnd()) {
    scanToken();
  }
  this->tokens.push_back(
      Token(TokenType::_EOF, "", "", this->line, this->column));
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
    // Something still to do!!
    std::unique_ptr<Error> err =
        std::make_unique<Error>("Unterminated String", DiagonisticLvl::ERROR,
                                Stages::SCANNER, this->line, this->column);
    engine.report(std::move(err));
  }
  advance();

  std::string value =
      this->sourceCode.substr(this->start + 1, this->current - this->start - 2);
  addToken(TokenType::STRING, value);
}

bool Scanner::isDigit(char ch) { return ch >= '0' && ch <= '9'; }

char Scanner::peekNext() {
  if (this->current + 1 >= this->sourceCode.length())
    return '\0';
  return this->sourceCode[this->current + 1];
}

void Scanner::number() {
  while (isDigit(peek())) {
    advance();
    this->column++;
  }

  if (peek() == '.' && isDigit(peekNext())) {
    advance();
    this->column++;
  }

  while (isDigit(peek())) {
    advance();
    this->column++;
  }

  std::string value =
      this->sourceCode.substr(this->start, this->current - this->start);
  addToken(TokenType::NUMBER, value);
}

void Scanner::identifier() {
  while (std::isalnum(peek())) {
    advance();
    this->column++;
  }

  std::string text =
      this->sourceCode.substr(this->start, this->current - this->start);
  TokenType type;

  auto it = keywords.find(text);
  if (it != keywords.end()) {
    type = it->second;
  } else {
    type = TokenType::IDENTIFIER;
  }

  addToken(type);
}

void Scanner::scanToken() {
  this->start = this->current;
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
    addToken(TokenType::MINUS);
    break;
  case '+':
    addToken(TokenType::PLUS);
    break;
  case ';':
    addToken(TokenType::SEMICOLON);
    break;
  case '*':
    addToken(TokenType::STAR);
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
    this->column = 0;
    break;
  case '"':
    string();
    break;

  // Error should be handled here!!
  default:
    if (isDigit(ch)) {
      number();
    } else if (std::isalpha(ch)) {
      identifier();
    } else {
      std::unique_ptr<Error> err =
          std::make_unique<Error>("Unrecognizable token", DiagonisticLvl::ERROR,
                                  Stages::SCANNER, this->line, this->column);
      this->engine.report(std::move(err));
      break;
    }
  }
}
