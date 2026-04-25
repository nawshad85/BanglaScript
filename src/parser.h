#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include <string>
#include "token.h"
#include "ast.h"

class Parser {
public:
    Parser(const std::vector<Token>& tokens);

    // Program & statement parsing
    std::unique_ptr<ProgramNode> parseProgram();
    std::unique_ptr<StmtNode> parseStatement();
    std::unique_ptr<DeclarationNode> parseDeclaration();
    std::unique_ptr<PrintNode> parsePrintStmt();

    // Expression parsing
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();

private:
    std::vector<Token> tokens;
    int pos;

    // Helper methods
    Token current();
    Token advance();
    bool check(TokenType type);
    bool isAtEnd();
    void expect(TokenType type, const std::string& errorMsg);
};

#endif