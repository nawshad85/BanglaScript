#include "symbol_table.h"

using namespace std;

bool SymbolTable::declare(const string& name, const string& type, int line) {
    if (symbols.find(name) != symbols.end()) {
        return false;
    }

    symbols[name] = SymbolInfo(name, type, line);
    return true;
}

SymbolInfo* SymbolTable::lookup(const string& name) {
    auto it = symbols.find(name);
    if (it != symbols.end()) {
        return &(it->second);
    }
    return nullptr;
}

bool SymbolTable::isDeclared(const string& name) const {
    return symbols.find(name) != symbols.end();
}

const unordered_map<string, SymbolInfo>& SymbolTable::getAllSymbols() const {
    return symbols;
} 
