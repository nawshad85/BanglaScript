#include "parser.h"
#include <iostream>
#include <sstream>

using namespace std;

Parser::Parser(const vector<Token>&tokens) : tokens(tokens), pos(0), errorCount(0) {}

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

void Parser::expect(TokenType type, const string& errorMsg) {
    if (check(type)) {
        advance();
    } else {
        reportError("Line " + to_string(current().line) + ": " + errorMsg);
    }
}

// --- Error Handling ---

void Parser::reportError(const string& msg) {
    errorCount++;
    errors.push_back("Syntax Error (" + msg + ")");
    cerr << "Syntax Error (" << msg << ")" << endl;
}

void Parser::synchronize() {
    while (!isAtEnd()) {
        if (tokens[pos > 0 ? pos - 1 : 0].type == TokenType::SEMICOLON) {
            return;
        }
        switch (current().type) {
            case TokenType::KEYWORD_DHORI:
            case TokenType::KEYWORD_DEKHAO:
            case TokenType::KEYWORD_JODI:
            case TokenType::KEYWORD_NAHOLE:
                return;
            default:
                advance();
        }
    }
}

int Parser::getErrorCount() const {
    return errorCount;
}

const vector<string>& Parser::getErrors() const {
    return errors;
}

const SymbolTable& Parser::getSymbolTable() const {
    return symbolTable;
}

// --- Program Parsing ---
unique_ptr<ProgramNode> Parser::parseProgram() {
    auto program = make_unique<ProgramNode>(1);
    while (!isAtEnd()) {
        auto stmt = parseStatement();
        if (stmt) {
            program->statements.push_back(move(stmt));
        }
    }
    return program;
}

unique_ptr<StmtNode> Parser::parseStatement() {
    if (check(TokenType::KEYWORD_DHORI)) {
        return parseDeclaration();
    }

    if (check(TokenType::KEYWORD_DEKHAO)) {
        return parsePrintStmt();
    }
    reportError("Line " + to_string(current().line) + ": Unexpected token '" + current().value + "'");
    synchronize();
    return nullptr;
}

unique_ptr<DeclarationNode> Parser::parseDeclaration() {
    int line = current().line;
    advance();

    if (!check(TokenType::TYPE_SONGKHA) && !check(TokenType::TYPE_DOSHOMIK)) {
        reportError("Line " + to_string(current().line) + ": Expected type after 'ধরি'");
        synchronize();
        return nullptr;
    }
    Token typeToken = advance();

    if (!check(TokenType::IDENTIFIER)) {
        reportError("Line " + to_string(current().line) + ": Expected variable name after type");
        synchronize();
        return nullptr;
    }
    Token nameToken = advance();

    if (!symbolTable.declare(nameToken.value, typeToken.value, line)) {
        reportError("Line " + to_string(line) + ": Variable '" + nameToken.value + "' is already declared");
    }

    expect(TokenType::ASSIGN, "Expected '=' in declaration");

    auto initializer = parseExpression();

    expect(TokenType::SEMICOLON, "Expected ';' after declaration");

    return make_unique<DeclarationNode>(
        typeToken.value, nameToken.value, move(initializer), line
    );
}

unique_ptr<PrintNode> Parser::parsePrintStmt() {
    int line = current().line;
    advance();

    expect(TokenType::LPAREN, "Expected '(' after 'দেখাও'");

    auto expr = parseExpression();

    expect(TokenType::RPAREN, "Expected ')' after expression");

    expect(TokenType::SEMICOLON, "Expected ';' after print statement");

    return make_unique<PrintNode>(move(expr), line);
}

// --- Expression Parsing ---
unique_ptr<ExprNode> Parser::parseExpression() {
    auto left = parseTerm();

    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        Token op = advance();
        auto right = parseTerm();
        left = make_unique<BinaryExprNode>(
            move(left), op.value, move(right), op.line
        );
    }
    return left;
}

unique_ptr<ExprNode> Parser::parseTerm() {
    auto left = parseFactor();
    
    while (check(TokenType::STAR) || check(TokenType::SLASH)) {
        Token op = advance();
        auto right = parseFactor();
        left = make_unique<BinaryExprNode>(
            move(left), op.value, move(right), op.line
        );
    }
    return left;
}

unique_ptr<ExprNode> Parser::parseFactor() {
    Token tok = current();

    if (check(TokenType::NUMBER_INT)) {
        advance();
        return make_unique<NumberLiteralNode>(tok.value, false, tok.line);
    }

    if (check(TokenType::NUMBER_FLOAT)) {
        advance();
        return make_unique<NumberLiteralNode>(tok.value, true, tok.line);
    }

    if (check(TokenType::IDENTIFIER)) {
        advance();
        if (!symbolTable.isDeclared(tok.value)) {
            reportError("Line " + to_string(tok.line) + ": Undeclared variable '" + tok.value + "'");
        }
        return make_unique<IdentifierNode>(tok.value, tok.line);
    }

    if (check(TokenType::LPAREN)) {
        advance();
        auto expr = parseExpression();

        if (check(TokenType::RPAREN)) {
            advance();
        } else {
            reportError("Line " + to_string(current().line) + ": Expected ')'");
        }
        return expr;
    }
    reportError("Line " + to_string(tok.line) + ": Unexpected token '" + tok.value + "'");
    advance();
    return nullptr;
} 