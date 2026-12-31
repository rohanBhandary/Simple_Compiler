#include "ast.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class SymbolTable {
  std::vector<std::unordered_map<std::string, DataType>> scopes{1};

public:
  void enter() { scopes.emplace_back(); }
  void exit() { scopes.pop_back(); }

  bool declare(const std::string &name, DataType type) {
    return scopes.back().emplace(name, type).second;
  }

  const DataType *lookup(const std::string &name) const {
    for (auto s = scopes.rbegin(); s != scopes.rend(); ++s) {
      auto found = s->find(name);
      if (found != s->end())
        return &found->second;
    }
    return nullptr;
  }
};
