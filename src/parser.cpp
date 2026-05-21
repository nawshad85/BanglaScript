#include "parser.h"
#include <iostream>
#include <sstream>

// --- Constructor ---
Parser::Parser(const std::vector<Token>& tokens)
    : tokens(tokens), pos(0), errorCount(0) {}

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

Token Parser::peek() {
    if (pos + 1 < (int)tokens.size()) {
        return tokens[pos + 1];
    }
    return Token(TokenType::END_OF_FILE, "", 0);
}

Token Parser::previous() {
    if (pos > 0) {
        return tokens[pos - 1];
    }
    return tokens[0];
}

// Expect a specific token type, report error if not found
void Parser::expect(TokenType type, const std::string& errorMsg) {
    if (check(type)) {
        advance();
    } else {
        int errorLine = previous().line;
        reportError("Line " + std::to_string(errorLine) + ": " + errorMsg);
    }
}

// --- Error Handling ---

// Report an error and store it
void Parser::reportError(const std::string& msg) {
    errorCount++;
    errors.push_back("Syntax Error (" + msg + ")");
    std::cerr << "Syntax Error (" << msg << ")" << std::endl;
}

// Error recovery: skip tokens until we find a semicolon or a keyword
// This allows the parser to continue and report multiple errors
void Parser::synchronize() {
    while (!isAtEnd()) {
        // If we just passed a semicolon, we're at a new statement
        if (tokens[pos > 0 ? pos - 1 : 0].type == TokenType::SEMICOLON) {
            return;
        }

        // If current token starts a new statement, stop here
        switch (current().type) {
            case TokenType::KEYWORD_DHORI:
            case TokenType::KEYWORD_DEKHAO:
            case TokenType::KEYWORD_JODI:
            case TokenType::KEYWORD_NAHOLE:
            case TokenType::KEYWORD_JOTOKHON:
                return;
            default:
                advance(); // skip this token
        }
    }
}

int Parser::getErrorCount() const {
    return errorCount;
}

const std::vector<std::string>& Parser::getErrors() const {
    return errors;
}

const SymbolTable& Parser::getSymbolTable() const {
    return symbolTable;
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

    // If-else: starts with যদি
    if (check(TokenType::KEYWORD_JODI)) {
        return parseIfElse();
    }

    // While loop: starts with যতক্ষণ
    if (check(TokenType::KEYWORD_JOTOKHON)) {
        return parseWhileLoop();
    }

    // Assignment: identifier followed by =
    if (check(TokenType::IDENTIFIER) && peek().type == TokenType::ASSIGN) {
        return parseAssignment();
    }

    // Unknown statement — report error and recover
    reportError("Line " + std::to_string(current().line) +
                ": Unexpected token '" + current().value + "'");
    synchronize();
    return nullptr;
}

// parseDeclaration: ধরি সংখ্যা ক = ১০;
std::unique_ptr<DeclarationNode> Parser::parseDeclaration() {
    int line = current().line;
    advance(); // consume ধরি

    // Expect a type (সংখ্যা or দশমিক)
    if (!check(TokenType::TYPE_SONGKHA) && !check(TokenType::TYPE_DOSHOMIK)) {
        reportError("Line " + std::to_string(current().line) +
                    ": Expected type after 'ধরি'");
        synchronize();
        return nullptr;
    }
    Token typeToken = advance();

    // Expect an identifier (variable name)
    if (!check(TokenType::IDENTIFIER)) {
        reportError("Line " + std::to_string(current().line) +
                    ": Expected variable name after type");
        synchronize();
        return nullptr;
    }
    Token nameToken = advance();

    // Register in symbol table (check for duplicates)
    if (!symbolTable.declare(nameToken.value, typeToken.value, line)) {
        reportError("Line " + std::to_string(line) +
                    ": Variable '" + nameToken.value + "' is already declared");
    }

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

    expect(TokenType::LPAREN, "Expected '(' after 'দেখাও'");

    auto expr = parseExpression();

    expect(TokenType::RPAREN, "Expected ')' after expression");

    expect(TokenType::SEMICOLON, "Expected ';' after print statement");

    return std::make_unique<PrintNode>(std::move(expr), line);
}

// parseAssignment: গ = গ - ১;
std::unique_ptr<AssignmentNode> Parser::parseAssignment() {
    int line = current().line;
    Token nameToken = advance(); // consume identifier

    // Check variable is declared
    if (!symbolTable.isDeclared(nameToken.value)) {
        reportError("Line " + std::to_string(line) +
                    ": Undeclared variable '" + nameToken.value + "'");
    }

    advance(); // consume =

    auto value = parseExpression();

    expect(TokenType::SEMICOLON, "Expected ';' after assignment");

    return std::make_unique<AssignmentNode>(nameToken.value, std::move(value), line);
}

// parseIfElse: যদি (condition) { ... } নাহলে { ... }
std::unique_ptr<IfElseNode> Parser::parseIfElse() {
    int line = current().line;
    advance(); 

    expect(TokenType::LPAREN, "Expected '(' after 'যদি'");

    auto condition = parseExpression();

    expect(TokenType::RPAREN, "Expected ')' after condition");

    expect(TokenType::LBRACE, "Expected '{' after condition");

    // Parse if-body statements
    std::vector<std::unique_ptr<StmtNode>> ifBody;
    while (!check(TokenType::RBRACE) && !isAtEnd()) {
        auto stmt = parseStatement();
        if (stmt) {
            ifBody.push_back(std::move(stmt));
        }
    }

    // Expect } to end if-body
    expect(TokenType::RBRACE, "Expected '}' after if body");

    // Optional: নাহলে { ... }
    std::vector<std::unique_ptr<StmtNode>> elseBody;
    if (check(TokenType::KEYWORD_NAHOLE)) {
        advance(); // consume নাহলে

        expect(TokenType::LBRACE, "Expected '{' after 'নাহলে'");

        while (!check(TokenType::RBRACE) && !isAtEnd()) {
            auto stmt = parseStatement();
            if (stmt) {
                elseBody.push_back(std::move(stmt));
            }
        }

        expect(TokenType::RBRACE, "Expected '}' after else body");
    }

    return std::make_unique<IfElseNode>(
        std::move(condition), std::move(ifBody), std::move(elseBody), line
    );
}

// parseWhileLoop: যতক্ষণ (condition) { ... }
std::unique_ptr<WhileLoopNode> Parser::parseWhileLoop() {
    int line = current().line;
    advance(); // consume যতক্ষণ

    expect(TokenType::LPAREN, "Expected '(' after 'যতক্ষণ'");

    auto condition = parseExpression();

    expect(TokenType::RPAREN, "Expected ')' after condition");

    expect(TokenType::LBRACE, "Expected '{' after condition");

    // Parse loop body statements
    std::vector<std::unique_ptr<StmtNode>> body;
    while (!check(TokenType::RBRACE) && !isAtEnd()) {
        auto stmt = parseStatement();
        if (stmt) {
            body.push_back(std::move(stmt));
        }
    }

    expect(TokenType::RBRACE, "Expected '}' after loop body");

    return std::make_unique<WhileLoopNode>(
        std::move(condition), std::move(body), line
    );
}

// --- Expression Parsing ---

// parseExpression: handles comparison operators (>, <, ==, !=, >=, <=)
// This is the top-level expression parser
std::unique_ptr<ExprNode> Parser::parseExpression() {
    auto left = parseComparison();

    while (check(TokenType::GT) || check(TokenType::LT) ||
           check(TokenType::EQ) || check(TokenType::NEQ) ||
           check(TokenType::GTE) || check(TokenType::LTE)) {
        Token op = advance();
        auto right = parseComparison();
        left = std::make_unique<BinaryExprNode>(
            std::move(left), op.value, std::move(right), op.line
        );
    }

    return left;
}

// parseComparison: handles + and - (addition/subtraction)
std::unique_ptr<ExprNode> Parser::parseComparison() {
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
        // Check if variable is declared
        if (!symbolTable.isDeclared(tok.value)) {
            reportError("Line " + std::to_string(tok.line) +
                        ": Undeclared variable '" + tok.value + "'");
        }
        return std::make_unique<IdentifierNode>(tok.value, tok.line);
    }

    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parseExpression();

        if (check(TokenType::RPAREN)) {
            advance();
        } else {
            reportError("Line " + std::to_string(current().line) +
                        ": Expected ')'");
        }

        return expr;
    }

    reportError("Line " + std::to_string(tok.line) +
                ": Unexpected token '" + tok.value + "'");
    advance();
    return nullptr;
}