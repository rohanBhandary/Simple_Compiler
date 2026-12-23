#include "DiagnosticEngine.hpp"
#include <iostream>
#include <utility>

namespace {
const char *levelToStr(DiagnosticLvl lvl) {
  switch (lvl) {
  case DiagnosticLvl::ERROR:
    return "ERROR";
  case DiagnosticLvl::WARNING:
    return "WARNING";
  case DiagnosticLvl::SUGGESTION:
    return "SUGGESTION";
  }
  return "UNKNOWN";
}

const char *stageToStr(Stages stage) {
  switch (stage) {
  case Stages::SCANNER:
    return "SCANNER";
  case Stages::PARSER:
    return "PARSER";
  case Stages::AST:
    return "AST";
  }
  return "UNKNOWN";
}
} // namespace

Error::Error(std::string msg, DiagnosticLvl lvl, Stages stage, int line,
             int col)
    : message(std::move(msg)), lvl(lvl), stage(stage), line(line), col(col) {}

void Error::print() const {
  std::cerr << "[" << this->line << ":" << this->col << "] "
            << levelToStr(this->lvl) << " [" << stageToStr(this->stage)
            << "]: " << this->message << "\n";
}

bool DEngine::hasErrors() const { return this->errCount > 0; }

void DEngine::report(std::unique_ptr<Error> err) {
  this->errors.push_back(std::move(err));
  this->errCount++;
}

void DEngine::printError() const {
  std::cerr << "Errors: " << this->errCount << "\n";
  for (const auto &err : errors) {
    err->print();
  }
}
