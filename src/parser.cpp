#include "parser.h"
#include <iostream>

// --- Constructor ---
Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

// --- Helper Methods ---

Token Parser::current() {
    if (pos < (int)tokens.size()) {
        return tokens[pos];
    }
    return Token(TokenType::END_OF_FILE, "", 0);
}

Token Parser::advance() {
    Token tok = current();
    if (!isAtEnd()) pos++;
    return tok;
}

bool Parser::check(TokenType type) {
    return current().type == type;
}

bool Parser::isAtEnd() {
    return current().type == TokenType::END_OF_FILE;
}

// Expect a specific token type, print error if not found
void Parser::expect(TokenType type, const std::string& errorMsg) {
    if (check(type)) {
        advance();
    } else {
        std::cerr << "Syntax Error (Line " << current().line
                  << "): " << errorMsg << std::endl;
    }
}

// --- Program Parsing ---

// parseProgram: parses all statements until end of file
std::unique_ptr<ProgramNode> Parser::parseProgram() {
    auto program = std::make_unique<ProgramNode>(1);

    while (!isAtEnd()) {
        auto stmt = parseStatement();
        if (stmt) {
            program->statements.push_back(std::move(stmt));
        }
    }

    return program;
}

// parseStatement: decides which kind of statement to parse
std::unique_ptr<StmtNode> Parser::parseStatement() {
    // Declaration: starts with ধরি
    if (check(TokenType::KEYWORD_DHORI)) {
        return parseDeclaration();
    }

    // Print: starts with দেখাও
    if (check(TokenType::KEYWORD_DEKHAO)) {
        return parsePrintStmt();
    }

    // Unknown statement
    std::cerr << "Syntax Error (Line " << current().line
              << "): Unexpected token '" << current().value << "'" << std::endl;
    advance(); // skip unknown token
    return nullptr;
}

// parseDeclaration: ধরি সংখ্যা ক = ১০;
std::unique_ptr<DeclarationNode> Parser::parseDeclaration() {
    int line = current().line;
    advance(); // consume ধরি

    // Expect a type (সংখ্যা or দশমিক)
    if (!check(TokenType::TYPE_SONGKHA) && !check(TokenType::TYPE_DOSHOMIK)) {
        std::cerr << "Syntax Error (Line " << current().line
                  << "): Expected type after 'ধরি'" << std::endl;
        return nullptr;
    }
    Token typeToken = advance(); // consume type

    // Expect an identifier (variable name)
    if (!check(TokenType::IDENTIFIER)) {
        std::cerr << "Syntax Error (Line " << current().line
                  << "): Expected variable name after type" << std::endl;
        return nullptr;
    }
    Token nameToken = advance(); // consume variable name

    // Expect =
    expect(TokenType::ASSIGN, "Expected '=' in declaration");

    // Parse the initializer expression
    auto initializer = parseExpression();

    // Expect ;
    expect(TokenType::SEMICOLON, "Expected ';' after declaration");

    return std::make_unique<DeclarationNode>(
        typeToken.value, nameToken.value, std::move(initializer), line
    );
}

// parsePrintStmt: দেখাও(ফল);
std::unique_ptr<PrintNode> Parser::parsePrintStmt() {
    int line = current().line;
    advance(); // consume দেখাও

    // Expect (
    expect(TokenType::LPAREN, "Expected '(' after 'দেখাও'");

    // Parse the expression to print
    auto expr = parseExpression();

    // Expect )
    expect(TokenType::RPAREN, "Expected ')' after expression");

    // Expect ;
    expect(TokenType::SEMICOLON, "Expected ';' after print statement");

    return std::make_unique<PrintNode>(std::move(expr), line);
}

// --- Expression Parsing ---

// parseExpression: handles + and -
std::unique_ptr<ExprNode> Parser::parseExpression() {
    auto left = parseTerm();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance();
        auto right = parseTerm();
        left = std::make_unique<BinaryExprNode>(
            std::move(left), op.value, std::move(right), op.line
        );
    }

    return left;
}

// parseTerm: handles * and /
std::unique_ptr<ExprNode> Parser::parseTerm() {
    auto left = parseFactor();

    while (check(TokenType::STAR) || check(TokenType::SLASH)) {
        Token op = advance();
        auto right = parseFactor();
        left = std::make_unique<BinaryExprNode>(
            std::move(left), op.value, std::move(right), op.line
        );
    }

    return left;
}

// parseFactor: handles numbers, identifiers, parenthesized expressions
std::unique_ptr<ExprNode> Parser::parseFactor() {
    Token tok = current();

    if (check(TokenType::NUMBER_INT)) {
        advance();
        return std::make_unique<NumberLiteralNode>(tok.value, false, tok.line);
    }

    if (check(TokenType::NUMBER_FLOAT)) {
        advance();
        return std::make_unique<NumberLiteralNode>(tok.value, true, tok.line);
    }

    if (check(TokenType::IDENTIFIER)) {
        advance();
        return std::make_unique<IdentifierNode>(tok.value, tok.line);
    }

    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parseExpression();

        if (check(TokenType::RPAREN)) {
            advance();
        } else {
            std::cerr << "Syntax Error (Line " << current().line
                      << "): Expected ')'" << std::endl;
        }

        return expr;
    }

    std::cerr << "Syntax Error (Line " << tok.line
              << "): Unexpected token '" << tok.value << "'" << std::endl;
    advance();
    return nullptr;
}