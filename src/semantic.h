#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <string>
#include <vector>
#include "ast.h"
#include "symbol_table.h"

class SemanticAnalyzer {
public:
    SemanticAnalyzer(SymbolTable& symbolTable);

    // Analyze the entire program
    void analyze(ProgramNode* program);

    // Error tracking
    int getErrorCount() const;
    const std::vector<std::string>& getErrors() const;

private:
    SymbolTable& symbolTable;
    int errorCount;
    std::vector<std::string> errors;

    // Analyze individual statements
    void analyzeStatement(StmtNode* stmt);
    void analyzeDeclaration(DeclarationNode* decl);
    void analyzePrint(PrintNode* print);
    void analyzeIfElse(IfElseNode* ifElse);
    void analyzeWhileLoop(WhileLoopNode* whileLoop);
    void analyzeAssignment(AssignmentNode* assign);

    // Determine the type of an expression
    // Returns "সংখ্যা", "দশমিক", or "unknown"
    std::string inferType(ExprNode* expr);

    void reportError(const std::string& msg);
};

#endif