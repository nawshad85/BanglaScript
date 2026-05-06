#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include <string>
#include "token.h"
#include "ast.h"
#include "symbol_table.h"

using namespace std;

class Parser {
public:
    Parser(const vector<Token>& tokens);

    // Program & statement parsing
    unique_ptr<ProgramNode> parseProgram();
    unique_ptr<StmtNode> parseStatement();
    unique_ptr<DeclarationNode> parseDeclaration();
    unique_ptr<PrintNode> parsePrintStmt();

    // Expression parsing
    unique_ptr<ExprNode> parseExpression();
    unique_ptr<ExprNode> parseTerm();
    unique_ptr<ExprNode> parseFactor();

    // Error tracking
    int getErrorCount() const;
    const vector<string>& getErrors() const;

    // Symbol table access
    const SymbolTable& getSymbolTable() const;

private:
    vector<Token> tokens;
    int pos;
    int errorCount;
    vector<string> errors;
    SymbolTable symbolTable;

    // Helper methods
    Token current();
    Token advance();
    bool check(TokenType type);
    bool isAtEnd();
    void expect(TokenType type, const string& errorMsg);

    // Error recovery
    void reportError(const string& msg);
    void synchronize();  // skip tokens until next statement boundary
};

#endif 
