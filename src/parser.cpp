#include "../include/header/parser.hpp"
#include "../include/header/token.hpp"
#include <stdexcept>
#include <string>

Parser::Parser(std::vector<Token> tks, DEngineSink &engine)
    : tokens(std::move(tks)), engine(engine) {};

Token Parser::current() { return this->tokens[this->pos]; }

bool Parser::isEOF() { return this->tokens[this->pos].type == TokenType::_EOF; }

Token Parser::advance() {
  if (isEOF()) {
    return Token(TokenType::_EOF, "", "", -1, -1);
  }
  this->pos++;
  return this->tokens[this->pos];
}

Token Parser::consume() {
  if (isEOF()) {
    return Token(TokenType::_EOF, "", "", -1, -1);
  }
  advance();
  return this->tokens[this->pos - 1];
}

Token Parser::expect(TokenType type, std::string msg) {
  if (current().type != type) {
    // Should handle and show the error here
    std::unique_ptr<Error> err =
        std::make_unique<Error>(msg, DiagonisticLvl::ERROR, Stages::PARSER,
                                this->current().line, this->current().column);
    this->engine.report(std::move(err));
  }
  advance();
  return this->tokens[this->pos - 1];
}

Token Parser::peekNext() {
  if (isEOF()) {
    return Token(TokenType::_EOF, "", "", -1, -1);
  }

  return this->tokens[this->pos + 1];
}

std::pair<int, int> Parser::infix_binding_power(std::string op) {
  if (op == "+" || op == "-") {
    return {1, 2};
  } else if (op == "*" || op == "/") {
    return {3, 4};
  }

  return {0, 0};
}

bool Parser::isBinaryOperator(TokenType type) {
  switch (type) {
  case TokenType::PLUS:
  case TokenType::MINUS:
  case TokenType::SLASH:
  case TokenType::STAR:
  case TokenType::GREATER:
  case TokenType::GREATER_EQUAL:
  case TokenType::LESS:
  case TokenType::LESS_EQUAL:
    return true;
  default:
    return false;
  }
}

BinaryOperator TokenToBinary(TokenType type) {
  switch (type) {
  case TokenType::PLUS:
    return BinaryOperator::PLUS;
  case TokenType::MINUS:
    return BinaryOperator::MINUS;
  case TokenType::SLASH:
    return BinaryOperator::SLASH;
  case TokenType::STAR:
    return BinaryOperator::STAR;
  case TokenType::GREATER:
    return BinaryOperator::GREATER;
  case TokenType::GREATER_EQUAL:
    return BinaryOperator::GREATER_EQUAL;
  case TokenType::LESS:
    return BinaryOperator::LESS;
  case TokenType::LESS_EQUAL:
    return BinaryOperator::LESS_EQUAL;
  default:
    throw std::runtime_error("Not a valid Binary Token");
  }
}

TokenType stringToTokenType(const std::string &str) {
  if (str == "+")
    return TokenType::PLUS;
  else if (str == "-")
    return TokenType::MINUS;
  else if (str == "/")
    return TokenType::SLASH;
  else if (str == "*")
    return TokenType::STAR;
  else if (str == ">")
    return TokenType::GREATER;
  else if (str == ">=")
    return TokenType::GREATER_EQUAL;
  else if (str == "<")
    return TokenType::LESS;
  else if (str == "<=")
    return TokenType::LESS_EQUAL;

  // Should handle the error here
  throw std::runtime_error("Unknown token symbol: " + str);
}

// Uses Pratt parser for parsing operator precedence grammer
std::unique_ptr<Expression> Parser::parseExpr(int min_bp) {
  // 1. Parse the left-hand side (prefix position)
  std::unique_ptr<Expression> left = parsePrimary();

  // 2. Infix loop — peek, check BP, then consume
  while (true) {
    Token opToken = current(); // peek, don't advance yet

    if (opToken.type == TokenType::_EOF)
      break;
    if (!isBinaryOperator(opToken.type))
      break;

    std::pair<int, int> bp = infix_binding_power(opToken.lexeme);
    int l_bp = bp.first;
    int r_bp = bp.second;
    if (l_bp < min_bp)
      break; // don't consume — let caller handle it

    advance(); // now consume the operator
    std::unique_ptr<Expression> right = parseExpr(r_bp);

    left =
        std::make_unique<BinaryExpr>(opToken, std::move(left), std::move(right),
                                     TokenToBinary(opToken.type));
  }

  return left;
}

std::unique_ptr<Statement> Parser::parseAssignStmt() {
  //  peek the 'var' keyword
  Token startToken = current();
  // Consume the var keyword
  advance();
  Token currentToken = expect(TokenType::IDENTIFIER, "Expected an identifier");
  std::unique_ptr<Identifier> varName =
      std::make_unique<Identifier>(currentToken, currentToken.lexeme);

  Token pkToken = current();

  if (pkToken.type == TokenType::SEMICOLON)
    return varName;
  // If not, expect a '=' and consume it
  expect(TokenType::EQUAL, "Expected an assignment operator");
  // Parse the RHS Expression
  std::unique_ptr<Expression> expr = parseExpr(0);

  expect(TokenType::SEMICOLON, "Expected a semi-colon");

  return std::make_unique<AssignStmt>(startToken, std::move(varName),
                                      std::move(expr));
}

std::unique_ptr<Statement> Parser::parseStmt() {
  Token currentToken = current();

  if (currentToken.type == TokenType::VAR) {
    return parseAssignStmt();
  }

  throw std::runtime_error("Parse error");
}

std::unique_ptr<Expression> Parser::parsePrimary() {
  // Peek the current token
  Token currToken = current();

  if (currToken.type == TokenType::NUMBER) {
    advance();
    return std::make_unique<NumericLiteral>(currToken,
                                            std::stof(currToken.lexeme));
  } else if (currToken.type == TokenType::STRING) {
    advance();
    return std::make_unique<StringLiteral>(currToken, currToken.literal);
  } else if (currToken.type == TokenType::IDENTIFIER) {
    advance();
    return std::make_unique<Identifier>(currToken, currToken.lexeme);
  } else if (currToken.type == TokenType::LEFT_PAREN) {
    advance();                // consume '('
    auto left = parseExpr(0); // parse inner expression
    expect(TokenType::RIGHT_PAREN,
           "Expected right paranthesis"); // consume ')', throw if missing
    advance();
    return left;
  } else {
    throw std::runtime_error("Parse error: unexpected token '" +
                             currToken.lexeme + "'");
  }
}

void Parser::synchronize() {
  advance();

  while (!isEOF()) {
    if (tokens[pos - 1].type == TokenType::SEMICOLON)
      return;

    switch (current().type) {
    case TokenType::CLASS:
    case TokenType::FUN:
    case TokenType::VAR:
    case TokenType::FOR:
    case TokenType::IF:
    case TokenType::WHILE:
    case TokenType::PRINT:
    case TokenType::RETURN:
      return;
    default:; // do nothing
    }

    advance();
  }
}

std::unique_ptr<ProgramAst> Parser::parse() {
  std::unique_ptr<ProgramAst> program = std::make_unique<ProgramAst>();

  while (current().type != TokenType::_EOF) {
    try {
      program->addStatement(parseStmt());
    } catch (const std::runtime_error &error) {
      synchronize();
    }
  }

  return program;
}
