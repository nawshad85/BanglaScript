#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include <string>
#include "token.h"
#include "ast.h"
#include "symbol_table.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens);

    // Program & statement parsing
    std::unique_ptr<ProgramNode> parseProgram();
    std::unique_ptr<StmtNode> parseStatement();
    std::unique_ptr<DeclarationNode> parseDeclaration();
    std::unique_ptr<PrintNode> parsePrintStmt();
    std::unique_ptr<IfElseNode> parseIfElse();
    std::unique_ptr<WhileLoopNode> parseWhileLoop();
    std::unique_ptr<AssignmentNode> parseAssignment();

    // Expression parsing
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseComparison();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();

    // Error tracking
    int getErrorCount() const;
    const std::vector<std::string>& getErrors() const;

    // Symbol table access
    const SymbolTable& getSymbolTable() const;

private:
    std::vector<Token> tokens;
    int pos;
    int errorCount;
    std::vector<std::string> errors;
    SymbolTable symbolTable;

    // Helper methods
    Token current();
    Token advance();
    Token peek();
    Token previous();
    bool check(TokenType type);
    bool isAtEnd();
    void expect(TokenType type, const std::string& errorMsg);

    // Error recovery
    void reportError(const std::string& msg);
    void synchronize();  // skip tokens until next statement boundary
};

#endif