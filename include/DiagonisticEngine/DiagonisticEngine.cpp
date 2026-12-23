#include "../header/DiagonisticEngine.hpp"
#include <iostream>

Error::Error(std::string msg, DiagonisticLvl lvl, Stages stage, int line,
             int col) {
  this->message = msg;
  this->lvl = lvl;
  this->col = col;
  this->line = line;
  this->stage = stage;
}

bool DEngine::hasErrors() const { return this->errCount >= 1; }

void Error::print() {
  std::cout << "[" << this->line << ":" << this->col << "]-\t" << this->message
            << "\n";
}

void DEngine::report(std::unique_ptr<Error> err) {
  this->errors.push_back(std::move(err));
  this->errCount++;
}

void DEngine::printError() const {
  std::cout << "Errors: " << this->errCount << std::endl;
  for (const auto &err : errors) {
    err->print();
  }
}
