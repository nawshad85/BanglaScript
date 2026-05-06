#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct SymbolInfo {
    string name;   
    string type;    
    int lineDeclared;    

    SymbolInfo() : name(""), type(""), lineDeclared(0) {}
    SymbolInfo(const string& name, const string& type, int line)
        : name(name), type(type), lineDeclared(line) {}
};

class SymbolTable {
public:
    bool declare(const string& name, const string& type, int line);

    SymbolInfo* lookup(const string& name);

    bool isDeclared(const string& name) const;

    const unordered_map<string, SymbolInfo>& getAllSymbols() const;

private:
    unordered_map<string, SymbolInfo> symbols;
};

#endif
