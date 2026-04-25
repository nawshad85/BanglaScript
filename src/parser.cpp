#include "parser.h"
#include <iostream>

// --- Constructor ---
Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

// --- Helper Methods ---

// Get current token without advancing
Token Parser::current() {
    if (pos < (int)tokens.size()) {
        return tokens[pos];
    }
    return Token(TokenType::END_OF_FILE, "", 0);
}

// Consume current token and move to next
Token Parser::advance() {
    Token tok = current();
    if (!isAtEnd()) pos++;
    return tok;
}

// Check if current token matches a given type
bool Parser::check(TokenType type) {
    return current().type == type;
}

// Check if we've reached the end
bool Parser::isAtEnd() {
    return current().type == TokenType::END_OF_FILE;
}

// --- Expression Parsing ---

// parseExpression: handles + and - (lowest precedence)
// Grammar: <expression> ::= <term> (("+" | "-") <term>)*
std::unique_ptr<ExprNode> Parser::parseExpression() {
    auto left = parseTerm();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance(); // consume the operator
        auto right = parseTerm();
        left = std::make_unique<BinaryExprNode>(
            std::move(left), op.value, std::move(right), op.line
        );
    }

    return left;
}

// parseTerm: handles * and / (higher precedence than +/-)
// Grammar: <term> ::= <factor> (("*" | "/") <factor>)*
std::unique_ptr<ExprNode> Parser::parseTerm() {
    auto left = parseFactor();

    while (check(TokenType::STAR) || check(TokenType::SLASH)) {
        Token op = advance(); // consume the operator
        auto right = parseFactor();
        left = std::make_unique<BinaryExprNode>(
            std::move(left), op.value, std::move(right), op.line
        );
    }

    return left;
}

// parseFactor: handles numbers, identifiers, and parenthesized expressions
// Grammar: <factor> ::= <number> | <identifier> | "(" <expression> ")"
std::unique_ptr<ExprNode> Parser::parseFactor() {
    Token tok = current();

    // Number literal (int or float)
    if (check(TokenType::NUMBER_INT)) {
        advance();
        return std::make_unique<NumberLiteralNode>(tok.value, false, tok.line);
    }

    if (check(TokenType::NUMBER_FLOAT)) {
        advance();
        return std::make_unique<NumberLiteralNode>(tok.value, true, tok.line);
    }

    // Identifier (variable name)
    if (check(TokenType::IDENTIFIER)) {
        advance();
        return std::make_unique<IdentifierNode>(tok.value, tok.line);
    }

    // Parenthesized expression: ( expression )
    if (check(TokenType::LPAREN)) {
        advance(); // consume (
        auto expr = parseExpression();

        if (check(TokenType::RPAREN)) {
            advance(); // consume )
        } else {
            std::cerr << "Syntax Error (Line " << current().line
                      << "): Expected ')'" << std::endl;
        }

        return expr;
    }

    // If nothing matched, report error
    std::cerr << "Syntax Error (Line " << tok.line
              << "): Unexpected token '" << tok.value << "'" << std::endl;
    advance(); // skip the bad token
    return nullptr;
}