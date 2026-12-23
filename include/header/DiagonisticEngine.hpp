#ifndef DIAGONISTIC_ENGINE_HPP
#define DIAGONISTIC_ENGINE_HPP

#include <memory>
#include <string>
#include <vector>

enum class DiagonisticLvl { ERROR, SUGGESTION, WARNING };
enum class Stages { SCANNER, PARSER, AST };

class Error {
public:
  std::string message;
  DiagonisticLvl lvl;
  Stages stage;
  int line;
  int col;

  Error(std::string msg, DiagonisticLvl lvl, Stages stage, int line, int col);
  void print();
};

class DEngineSink {
public:
  DEngineSink() = default;
  ~DEngineSink() = default;
  virtual void report(std::unique_ptr<Error> errors) = 0;
};

class DEngine : public DEngineSink {
public:
  std::vector<std::unique_ptr<Error>> errors;
  bool hasError = false;
  unsigned int errCount = 0;

  DEngine() = default;
  ~DEngine() = default;
  void report(std::unique_ptr<Error> err) override;
  bool hasErrors() const;
  void printError() const;
};

#endif
