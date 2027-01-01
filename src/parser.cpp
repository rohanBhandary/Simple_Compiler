#include "parser/parser.hpp"
#include "DiagnosticEngine.hpp"
#include "ast.hpp"
#include "ast/Expressions.hpp"
#include "ast/Statements.hpp"
#include <iostream>

namespace {
BinaryOperator tokenToBinary(TokenType type) {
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
  case TokenType::EQUAL_EQUAL:
    return BinaryOperator::EQUAL_EQUAL;
  case TokenType::BANG_EQUAL:
    return BinaryOperator::BANG_EQUAL;
  default:
    throw std::runtime_error("Not a valid binary operator token");
  }
}
} // namespace

UnaryOperator tokenToUnary(TokenType type) {
  switch (type) {
  case TokenType::BANG:
    return UnaryOperator::BANG;
  case TokenType::MINUS:
    return UnaryOperator::MINUS;
  default:
    throw std::runtime_error("Not a valid unary operator token");
  }
}

bool Parser::isDataType(TokenType type) const {
  switch (type) {
  case TokenType::Int:
  case TokenType::Str:
  case TokenType::Bool:
    return true;
  default:
    return false;
  }
}

DataType tokenToDataType(TokenType type) {
  switch (type) {
  case TokenType::Int:
    return DataType::Int;
  case TokenType::Bool:
    return DataType::Bool;
  case TokenType::Str:
    return DataType::Str;
  default:
    throw std::runtime_error("Not a valid Datatype");
  }
}

Parser::Parser(std::vector<Token> tks, DEngineSink &engine)
    : tokens(std::move(tks)), engine(engine) {}

Token Parser::current() const {
  if (this->pos >= this->tokens.size()) {
    return Token(TokenType::_EOF, "", "", -1, -1);
  }
  return this->tokens[this->pos];
}

bool Parser::isEOF() const {
  return this->pos >= this->tokens.size() ||
         this->tokens[this->pos].type == TokenType::_EOF;
}

Token Parser::advance() {
  if (isEOF()) {
    return current();
  }
  this->pos++;
  return current();
}

Token Parser::consume() {
  Token tok = current();
  if (!isEOF()) {
    this->pos++;
  }
  return tok;
}

Token Parser::expect(TokenType type, const std::string &msg) {
  Token tok = current();
  if (tok.type != type) {
    this->engine.report(std::make_unique<Error>(
        msg, DiagnosticLvl::ERROR, Stages::PARSER, tok.line, tok.column));
    return tok;
  }
  return consume();
}

Token Parser::peekNext() const {
  if (this->pos + 1 >= this->tokens.size()) {
    return Token(TokenType::_EOF, "", "", -1, -1);
  }
  return this->tokens[this->pos + 1];
}

std::pair<int, int> Parser::infix_binding_power(TokenType type) const {
  switch (type) {
  case TokenType::EQUAL_EQUAL:
  case TokenType::BANG_EQUAL:
    return {1, 2};
  case TokenType::LESS:
  case TokenType::LESS_EQUAL:
  case TokenType::GREATER:
  case TokenType::GREATER_EQUAL:
    return {3, 4};
  case TokenType::PLUS:
  case TokenType::MINUS:
    return {5, 6};
  case TokenType::STAR:
  case TokenType::SLASH:
    return {7, 8};
  default:
    return {0, 0};
  }
}

bool Parser::isBinaryOperator(TokenType type) const {
  switch (type) {
  case TokenType::PLUS:
  case TokenType::MINUS:
  case TokenType::SLASH:
  case TokenType::STAR:
  case TokenType::GREATER:
  case TokenType::GREATER_EQUAL:
  case TokenType::LESS:
  case TokenType::LESS_EQUAL:
  case TokenType::EQUAL_EQUAL:
  case TokenType::BANG_EQUAL:
    return true;
  default:
    return false;
  }
}

int Parser::prefix_binding_power(TokenType type) const {
  switch (type) {
  case TokenType::BANG:
  case TokenType::MINUS:
    return 9;
  default:
    return 0;
  }
}

bool Parser::isUnaryOperator(TokenType type) const {
  return type == TokenType::BANG || type == TokenType::MINUS;
}

// Pratt parser for operator precedence expressions
std::unique_ptr<Expression> Parser::parseExpr(int min_bp) {
  std::unique_ptr<Expression> left;
  Token currToken = current();

  if (isUnaryOperator(currToken.type)) {
    advance();
    int r_bp = prefix_binding_power(currToken.type);
    std::unique_ptr<Expression> operand = parseExpr(r_bp);
    left = std::make_unique<UnaryExpr>(currToken, std::move(operand),
                                       tokenToUnary(currToken.type));
  } else {
    left = parsePrimary();
  }

  while (true) {
    Token opToken = current();

    if (opToken.type == TokenType::_EOF || !isBinaryOperator(opToken.type))
      break;

    auto [l_bp, r_bp] = infix_binding_power(opToken.type);
    if (l_bp < min_bp)
      break;

    advance();
    std::unique_ptr<Expression> right = parseExpr(r_bp);

    left =
        std::make_unique<BinaryExpr>(opToken, std::move(left), std::move(right),
                                     tokenToBinary(opToken.type));
  }

  return left;
}

DataType Parser::parseType() {
  if (current().lexeme == "Int") {
    advance();
    return DataType::Int;
  }
  if (current().lexeme == "Bool") {
    advance();
    return DataType::Bool;
  }
  if (current().lexeme == "Str") {
    advance();
    return DataType::Str;
  }
  throw std::runtime_error("Unknown Data Type");
}

std::unique_ptr<Statement> Parser::parseVarStmt() {
  Token keyword = consume();
  Token name = expect(TokenType::IDENTIFIER, "Expected Identifier");
  expect(TokenType::SEMICOLON, "Expected ':' after variable name");
  DataType type = parseType();
  expect(TokenType::EQUAL, "Expected '=' after Datatype");
  auto value = parseExpr(0);
  expect(TokenType::SEMICOLON, "Expected ';' after value");

  return std::make_unique<VarStmt>(keyword, name.lexeme, type,
                                   std::move(value));
}

std::unique_ptr<Statement> Parser::parseAssignStmt() {
  Token startToken = consume(); // consume 'var'
  Token nameToken = expect(TokenType::IDENTIFIER, "Expected an identifier");
  expect(TokenType::COLON, "Expected a colon");
  if (!isDataType(current().type)) {
    auto err = std::make_unique<Error>("DataType declaration is incorrect",
                                       DiagnosticLvl::ERROR, Stages::PARSER,
                                       startToken.line, startToken.column);
    engine.report(std::move(err));
    // exit(1);
  }

  auto varName = std::make_unique<Identifier>(nameToken, nameToken.lexeme,
                                              tokenToDataType(current().type));
  advance();

  if (current().type == TokenType::SEMICOLON) {
    advance(); // consume ';'
    return std::make_unique<AssignStmt>(startToken, std::move(varName),
                                        nullptr);
  }

  expect(TokenType::EQUAL, "Expected '=' after variable name");
  std::unique_ptr<Expression> expr = parseExpr(0);
  expect(TokenType::SEMICOLON, "Expected ';'");

  return std::make_unique<AssignStmt>(startToken, std::move(varName),
                                      std::move(expr));
}

std::unique_ptr<Statement> Parser::parseStmt() {
  Token curr = current();

  if (curr.type == TokenType::VAR) {
    return parseVarStmt();
  } else if (curr.type == TokenType::PRINT) {
    return parsePrintStmt();
  }

  std::string msg = "Unexpected token '" + curr.lexeme + "' at statement start";
  this->engine.report(std::make_unique<Error>(
      msg, DiagnosticLvl::ERROR, Stages::PARSER, curr.line, curr.column));
  throw std::runtime_error(msg);
}

std::unique_ptr<Statement> Parser::parsePrintStmt() {
  Token curr = consume(); // consume the print keyword

  expect(TokenType::LEFT_PAREN, "Expected '('");
  std::unique_ptr<Expression> expr = parseExpr(0);
  expect(TokenType::RIGHT_PAREN, "Expected ')'");
  expect(TokenType::SEMICOLON, "Expected ';'");
  return std::make_unique<PrintStmt>(curr, std::move(expr));
}

std::unique_ptr<Expression> Parser::parsePrimary() {
  Token currToken = current();

  if (currToken.type == TokenType::NUMBER) {
    advance();
    return std::make_unique<NumericLiteral>(currToken,
                                            std::stof(currToken.lexeme));
  }
  if (currToken.type == TokenType::STRING) {
    advance();
    return std::make_unique<StringLiteral>(currToken, currToken.literal);
  }
  if (currToken.type == TokenType::TRUE) {
    advance();
    return std::make_unique<BooleanLiteral>(currToken, true);
  }
  if (currToken.type == TokenType::FALSE) {
    advance();
    return std::make_unique<BooleanLiteral>(currToken, false);
  }
  if (currToken.type == TokenType::NIL) {
    advance();
    return std::make_unique<NilLiteral>(currToken);
  }
  if (currToken.type == TokenType::IDENTIFIER) {
    advance();
    // TODO: MUST LOOK AT THE LOOKUP TABLE FOR DATATYPE
    return std::make_unique<Identifier>(currToken, currToken.lexeme,
                                        DataType::Int);
  }
  if (currToken.type == TokenType::LEFT_PAREN) {
    advance(); // consume '('
    auto inner = parseExpr(0);
    expect(TokenType::RIGHT_PAREN, "Expected ')'");
    return inner;
  }

  std::string msg = "Unexpected token '" + currToken.lexeme + "'";
  this->engine.report(std::make_unique<Error>(msg, DiagnosticLvl::ERROR,
                                              Stages::PARSER, currToken.line,
                                              currToken.column));
  throw std::runtime_error(msg);
}

void Parser::synchronize() {
  advance();

  while (!isEOF()) {
    if (this->tokens[this->pos - 1].type == TokenType::SEMICOLON)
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
    default:
      break;
    }

    advance();
  }
}

std::unique_ptr<ProgramAST> Parser::parse() {
  auto program = std::make_unique<ProgramAST>(current());

  while (!isEOF()) {
    try {
      program->addStatement(parseStmt());
    } catch (const std::runtime_error &e) {
      std::cerr << "Parse error: " << e.what() << "\n";
      synchronize();
    }
  }
  return program;
}
