#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <string>
#include <vector>
#include "ast.h"
#include "symbol_table.h"

using namespace std;

class SemanticAnalyzer {
public:
    SemanticAnalyzer(SymbolTable& symbolTable);

    // Analyze the entire program
    void analyze(ProgramNode* program);

    // Error tracking
    int getErrorCount() const;
    const vector<string>& getErrors() const;

private:
    SymbolTable& symbolTable;
    int errorCount;
    vector<string> errors;

    // Analyze individual statements
    void analyzeStatement(StmtNode* stmt);
    void analyzeDeclaration(DeclarationNode* decl);
    void analyzePrint(PrintNode* print);

    // Determine the type of an expression
    // Returns "সংখ্যা", "দশমিক", or "unknown"
    string inferType(ExprNode* expr);

    void reportError(const string& msg);
};

#endif
