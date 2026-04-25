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

    // Expression parsing 
    std::unique_ptr<ExprNode> parseExpression();
    std::unique_ptr<ExprNode> parseTerm();
    std::unique_ptr<ExprNode> parseFactor();

private:
    std::vector<Token> tokens;
    int pos;

    // Helper methods
    Token current();           // get current token
    Token advance();           // consume current and move to next
    bool check(TokenType type); // check if current token matches
    bool isAtEnd();
};

#endif