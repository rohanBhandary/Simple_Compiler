#ifndef DIAGNOSTIC_ENGINE_HPP
#define DIAGNOSTIC_ENGINE_HPP

#include <memory>
#include <string>
#include <vector>

enum class DiagnosticLvl { ERROR, SUGGESTION, WARNING };
enum class Stages { SCANNER, PARSER, AST };

class Error {
public:
  std::string message;
  DiagnosticLvl lvl;
  Stages stage;
  int line;
  int col;

  Error(std::string msg, DiagnosticLvl lvl, Stages stage, int line, int col);
  void print() const;
};

class DEngineSink {
public:
  DEngineSink() = default;
  virtual ~DEngineSink() = default;
  virtual void report(std::unique_ptr<Error> error) = 0;
};

class DEngine : public DEngineSink {
public:
  std::vector<std::unique_ptr<Error>> errors;
  unsigned int errCount = 0;

  DEngine() = default;
  ~DEngine() override = default;
  void report(std::unique_ptr<Error> err) override;
  bool hasErrors() const;
  void printError() const;
};

#endif
