#include "../include/header/DiagonisticEngine.hpp"
#include "../include/header/parser.hpp"
#include "../include/header/scanner.hpp"
#include "../include/header/token.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Global Variable
bool hadError = false;

void run(std::string sourceCode) {
  std::unique_ptr<DEngine> engine = std::make_unique<DEngine>();
  Scanner scanner{sourceCode, *engine};
  std::vector<Token> tokens = scanner.generateTokens();
  Parser parser{tokens, *engine};

  std::unique_ptr<ProgramAst> program = parser.parse();
  program->print();

  if (engine->hasErrors()) {
    engine->printError();
  }
}

void runFile(std::string fileName) {
  std::ifstream inputFile(fileName);

  if (!inputFile.is_open()) {
    std::cerr << fileName << " " << "couldn't  be opened" << std::endl;
    exit(EXIT_FAILURE);
  }

  std::stringstream buffer;
  buffer << inputFile.rdbuf();
  inputFile.close();
  std::string sourceCode = buffer.str();

  run(sourceCode);

  if (hadError)
    exit(EXIT_FAILURE);
}

void runPrompt() {
  std::string prompt;

  while (true) {
    std::cout << "> ";
    std::getline(std::cin, prompt);
    if (prompt == "")
      break;
    run(prompt);
    hadError = false;
    std::cout << "\n";
  }
}

int main(int argc, char *argv[]) {
  std::string repl;
  if (argc == 2) {
    repl = argv[1];
  }

  if (argc == 1) {
    std::cout << "Usage: jilox [script] or jilox REPL";
    exit(EXIT_FAILURE);
  } else if (argc == 2 && repl == "REPL") {
    runPrompt();
  } else {
    runFile(argv[1]);
  }

  return 0;
}
