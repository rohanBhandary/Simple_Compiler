#ifndef AST_HPP
#define AST_HPP

enum class BinaryOperator {
  PLUS,
  MINUS,
  STAR,
  SLASH,
  GREATER,
  GREATER_EQUAL,
  LESS_EQUAL,
  LESS,
  EQUAL_EQUAL,
  BANG_EQUAL
};

enum class UnaryOperator { BANG, MINUS };
enum class DataType { Unknown, Int, Str, Bool };

#endif
