#include "symbol_table.h"


bool SymbolTable::declare(const std::string& name, const std::string& type, int line) {
    if (symbols.find(name) != symbols.end()) {
        return false;
    }

    symbols[name] = SymbolInfo(name, type, line);
    return true;
}

SymbolInfo* SymbolTable::lookup(const std::string& name) {
    auto it = symbols.find(name);
    if (it != symbols.end()) {
        return &(it->second);
    }
    return nullptr;
}

bool SymbolTable::isDeclared(const std::string& name) const {
    return symbols.find(name) != symbols.end();
}

const std::unordered_map<std::string, SymbolInfo>& SymbolTable::getAllSymbols() const {
    return symbols;
} 