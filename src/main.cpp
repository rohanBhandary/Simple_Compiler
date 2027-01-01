#include "DiagnosticEngine.hpp"
#include "lexer/scanner.hpp"
#include "lexer/token.hpp"
#include "parser/parser.hpp"
#include "sema/TypeChecker.hpp"
#include "tools/ASTPrinter.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

bool run(const std::string &sourceCode) {
  const auto engine = std::make_unique<DEngine>();
  Scanner scanner{sourceCode, *engine};
  std::vector<Token> tokens = scanner.generateTokens();
  Parser parser{std::move(tokens), *engine};

  auto program = parser.parse();

  ASTPrinter printer;
  TypeChecker checker;
  program->accept(printer);
  program->accept(checker);

  for (const auto &e : checker.errors) {
    std::cerr << e << "\n";
  }

  // if (engine->hasErrors()) {
  //   engine->printError();
  //   return false;
  // }

  return true;
}

void runFile(const std::string &fileName) {
  std::ifstream inputFile(fileName);

  if (!inputFile.is_open()) {
    std::cerr << fileName << " couldn't be opened\n";
    std::exit(EXIT_FAILURE);
  }

  std::stringstream buffer;
  buffer << inputFile.rdbuf();
  inputFile.close();

  if (!run(buffer.str())) {
    std::exit(EXIT_FAILURE);
  }
}

void runPrompt() {
  std::string prompt;

  while (true) {
    std::cout << "> ";
    if (!std::getline(std::cin, prompt) || prompt.empty())
      break;
    run(prompt);
    std::cout << "\n";
  }
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    std::cerr << "Usage: jilox [script] or jilox REPL\n";
    return EXIT_FAILURE;
  }

  if (argc == 2 && std::string(argv[1]) == "REPL") {
    runPrompt();
  } else {
    runFile(argv[1]);
  }

  return EXIT_SUCCESS;
}
