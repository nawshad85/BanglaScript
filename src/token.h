#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    // Keywords
    KEYWORD_DHORI,
    KEYWORD_DEKHAO,
    KEYWORD_JODI,
    KEYWORD_NAHOLE,
    KEYWORD_JOTOKHON,

    // Data types
    TYPE_SONGKHA,
    TYPE_DOSHOMIK,

    // Literals
    NUMBER_INT,
    NUMBER_FLOAT,

    // Identifier (Bangla variable names)
    IDENTIFIER,

    // Arithmetic operators
    PLUS,
    MINUS,
    STAR,
    SLASH,

    // Assignment
    ASSIGN,

    // Comparison operators
    GT,
    LT,
    EQ,
    NEQ,
    GTE,
    LTE,

    // Punctuation
    SEMICOLON,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,

    // Special
    END_OF_FILE,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
    int line;

    Token(TokenType type, const std::string& value, int line)
        : type(type), value(value), line(line) {}
};

inline std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::KEYWORD_DHORI:   return "KEYWORD_DHORI";
        case TokenType::KEYWORD_DEKHAO:  return "KEYWORD_DEKHAO";
        case TokenType::KEYWORD_JODI:    return "KEYWORD_JODI";
        case TokenType::KEYWORD_NAHOLE:  return "KEYWORD_NAHOLE";
        case TokenType::KEYWORD_JOTOKHON: return "KEYWORD_JOTOKHON";
        case TokenType::TYPE_SONGKHA:    return "TYPE_SONGKHA";
        case TokenType::TYPE_DOSHOMIK:   return "TYPE_DOSHOMIK";
        case TokenType::NUMBER_INT:      return "NUMBER_INT";
        case TokenType::NUMBER_FLOAT:    return "NUMBER_FLOAT";
        case TokenType::IDENTIFIER:      return "IDENTIFIER";
        case TokenType::PLUS:            return "PLUS";
        case TokenType::MINUS:           return "MINUS";
        case TokenType::STAR:            return "STAR";
        case TokenType::SLASH:           return "SLASH";
        case TokenType::ASSIGN:          return "ASSIGN";
        case TokenType::GT:              return "GT";
        case TokenType::LT:             return "LT";
        case TokenType::EQ:              return "EQ";
        case TokenType::NEQ:             return "NEQ";
        case TokenType::GTE:             return "GTE";
        case TokenType::LTE:             return "LTE";
        case TokenType::SEMICOLON:       return "SEMICOLON";
        case TokenType::LPAREN:          return "LPAREN";
        case TokenType::RPAREN:          return "RPAREN";
        case TokenType::LBRACE:          return "LBRACE";
        case TokenType::RBRACE:          return "RBRACE";
        case TokenType::END_OF_FILE:     return "END_OF_FILE";
        case TokenType::UNKNOWN:         return "UNKNOWN";
        default:                         return "UNKNOWN";
    }
}

#endif 