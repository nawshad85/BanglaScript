#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <vector>

struct SymbolInfo {
    std::string name;   
    std::string type;    
    int lineDeclared;    

    SymbolInfo() : name(""), type(""), lineDeclared(0) {}
    SymbolInfo(const std::string& name, const std::string& type, int line)
        : name(name), type(type), lineDeclared(line) {}
};

class SymbolTable {
public:
    bool declare(const std::string& name, const std::string& type, int line);

    SymbolInfo* lookup(const std::string& name);

    bool isDeclared(const std::string& name) const;

    const std::unordered_map<std::string, SymbolInfo>& getAllSymbols() const;

private:
    std::unordered_map<std::string, SymbolInfo> symbols;
};

#endif