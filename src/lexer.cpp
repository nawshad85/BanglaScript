#include "lexer.h"
#include <iostream>

// --- Constructor ---
Lexer::Lexer(const std::string& source) : source(source), pos(0), line(1) {}

// --- UTF-8 Helpers ---

// Returns how many bytes a UTF-8 character uses based on its first byte
int Lexer::utf8CharLen(unsigned char byte) {
    if (byte < 0x80) return 1;       // 0xxxxxxx  — ASCII
    if ((byte & 0xE0) == 0xC0) return 2; // 110xxxxx
    if ((byte & 0xF0) == 0xE0) return 3; // 1110xxxx  — Bangla chars fall here
    if ((byte & 0xF8) == 0xF0) return 4; // 11110xxx
    return 1; // fallback
}

// Decode one Unicode codepoint at current pos, advance pos
uint32_t Lexer::decodeUTF8Char() {
    if (isAtEnd()) return 0;

    unsigned char byte = source[pos];
    uint32_t codepoint = 0;
    int len = utf8CharLen(byte);

    if (len == 1) {
        codepoint = byte;
    } else if (len == 2) {
        codepoint = byte & 0x1F;
        codepoint = (codepoint << 6) | (source[pos + 1] & 0x3F);
    } else if (len == 3) {
        codepoint = byte & 0x0F;
        codepoint = (codepoint << 6) | (source[pos + 1] & 0x3F);
        codepoint = (codepoint << 6) | (source[pos + 2] & 0x3F);
    } else if (len == 4) {
        codepoint = byte & 0x07;
        codepoint = (codepoint << 6) | (source[pos + 1] & 0x3F);
        codepoint = (codepoint << 6) | (source[pos + 2] & 0x3F);
        codepoint = (codepoint << 6) | (source[pos + 3] & 0x3F);
    }

    pos += len;
    return codepoint;
}

// Peek at the next codepoint without advancing pos
uint32_t Lexer::peekUTF8Char() {
    int savedPos = pos;
    uint32_t cp = decodeUTF8Char();
    pos = savedPos;
    return cp;
}

// Extract the raw UTF-8 bytes of one character at current pos (does NOT advance)
std::string Lexer::extractUTF8Char() {
    if (isAtEnd()) return "";
    int len = utf8CharLen((unsigned char)source[pos]);
    return source.substr(pos, len);
}

// --- Character Classification ---

// Bangla digits: ০(U+09E6) to ৯(U+09EF)
bool Lexer::isBanglaDigit(uint32_t cp) {
    return cp >= 0x09E6 && cp <= 0x09EF;
}

// Bangla letters: U+0980 to U+09FF, excluding the digit range
bool Lexer::isBanglaLetter(uint32_t cp) {
    return (cp >= 0x0980 && cp <= 0x09E5) || (cp >= 0x09F0 && cp <= 0x09FF);
}

// Convert a Bangla digit codepoint to its integer value (০=0, ১=1, ... ৯=9)
int Lexer::banglaDigitToInt(uint32_t cp) {
    return cp - 0x09E6;
}

bool Lexer::isAtEnd() {
    return pos >= (int)source.size();
}

// --- Whitespace & Newlines ---

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char ch = source[pos];
        if (ch == '\n') {
            line++;
            pos++;
        } else if (ch == ' ' || ch == '\t' || ch == '\r') {
            pos++;
        } else {
            break;
        }
    }
}

// --- Read a Bangla number (integer or float) ---
// Supports: ১০, ৩.১৪, also regular digits 10, 3.14

Token Lexer::readNumber() {
    std::string raw;       // the original Bangla text
    std::string converted; // the English digit equivalent
    bool isFloat = false;
    int startLine = line;

    // Check if it starts with a Bangla digit or ASCII digit
    while (!isAtEnd()) {
        uint32_t cp = peekUTF8Char();

        if (isBanglaDigit(cp)) {
            raw += extractUTF8Char();
            converted += std::to_string(banglaDigitToInt(cp));
            decodeUTF8Char(); // advance
        } else if (cp >= '0' && cp <= '9') {
            raw += source[pos];
            converted += source[pos];
            pos++;
        } else if (cp == '.' && !isFloat) {
            isFloat = true;
            raw += '.';
            converted += '.';
            pos++;
        } else {
            break;
        }
    }

    TokenType type = isFloat ? TokenType::NUMBER_FLOAT : TokenType::NUMBER_INT;
    return Token(type, converted, startLine);
}

// --- Read a Bangla word (keyword, type, or identifier) ---

Token Lexer::readBanglaWord() {
    std::string word;
    int startLine = line;

    while (!isAtEnd()) {
        uint32_t cp = peekUTF8Char();
        if (isBanglaLetter(cp) || isBanglaDigit(cp)) {
            word += extractUTF8Char();
            decodeUTF8Char(); // advance
        } else {
            break;
        }
    }

    // Match against keywords and types
    if (word == "\xe0\xa6\xa7\xe0\xa6\xb0\xe0\xa6\xbf") {             // ধরি
        return Token(TokenType::KEYWORD_DHORI, word, startLine);
    }
    if (word == "\xe0\xa6\xa6\xe0\xa7\x87\xe0\xa6\x96\xe0\xa6\xbe\xe0\xa6\x93") { // দেখাও
        return Token(TokenType::KEYWORD_DEKHAO, word, startLine);
    }
    if (word == "\xe0\xa6\xaf\xe0\xa6\xa6\xe0\xa6\xbf") {             // যদি
        return Token(TokenType::KEYWORD_JODI, word, startLine);
    }
    if (word == "\xe0\xa6\xa8\xe0\xa6\xbe\xe0\xa6\xb9\xe0\xa6\xb2\xe0\xa7\x87") { // নাহলে
        return Token(TokenType::KEYWORD_NAHOLE, word, startLine);
    }
    if (word == "\xe0\xa6\xaf\xe0\xa6\xa4\xe0\xa6\x95\xe0\xa7\x8d\xe0\xa6\xb7\xe0\xa6\xa3") { // যতক্ষণ
        return Token(TokenType::KEYWORD_JOTOKHON, word, startLine);
    }
    if (word == "\xe0\xa6\xb8\xe0\xa6\x82\xe0\xa6\x96\xe0\xa7\x8d\xe0\xa6\xaf\xe0\xa6\xbe") { // সংখ্যা
        return Token(TokenType::TYPE_SONGKHA, word, startLine);
    }
    if (word == "\xe0\xa6\xa6\xe0\xa6\xb6\xe0\xa6\xae\xe0\xa6\xbf\xe0\xa6\x95") { // দশমিক
        return Token(TokenType::TYPE_DOSHOMIK, word, startLine);
    }

    // Not a keyword — it's an identifier (variable name)
    return Token(TokenType::IDENTIFIER, word, startLine);
}

// --- Read an operator or punctuation ---

Token Lexer::readOperatorOrPunct() {
    char ch = source[pos];
    int startLine = line;
    pos++;

    switch (ch) {
        case '+': return Token(TokenType::PLUS, "+", startLine);
        case '-': return Token(TokenType::MINUS, "-", startLine);
        case '*': return Token(TokenType::STAR, "*", startLine);
        case '/': return Token(TokenType::SLASH, "/", startLine);
        case ';': return Token(TokenType::SEMICOLON, ";", startLine);
        case '(': return Token(TokenType::LPAREN, "(", startLine);
        case ')': return Token(TokenType::RPAREN, ")", startLine);
        case '{': return Token(TokenType::LBRACE, "{", startLine);
        case '}': return Token(TokenType::RBRACE, "}", startLine);

        // Two-character operators: ==, !=, >=, <=
        case '=':
            if (!isAtEnd() && source[pos] == '=') {
                pos++;
                return Token(TokenType::EQ, "==", startLine);
            }
            return Token(TokenType::ASSIGN, "=", startLine);

        case '!':
            if (!isAtEnd() && source[pos] == '=') {
                pos++;
                return Token(TokenType::NEQ, "!=", startLine);
            }
            return Token(TokenType::UNKNOWN, "!", startLine);

        case '>':
            if (!isAtEnd() && source[pos] == '=') {
                pos++;
                return Token(TokenType::GTE, ">=", startLine);
            }
            return Token(TokenType::GT, ">", startLine);

        case '<':
            if (!isAtEnd() && source[pos] == '=') {
                pos++;
                return Token(TokenType::LTE, "<=", startLine);
            }
            return Token(TokenType::LT, "<", startLine);

        default:
            return Token(TokenType::UNKNOWN, std::string(1, ch), startLine);
    }
}

// --- Main tokenize function ---

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!isAtEnd()) {
        skipWhitespace();
        if (isAtEnd()) break;

        uint32_t cp = peekUTF8Char();

        // Bangla digit or ASCII digit → number
        if (isBanglaDigit(cp) || (cp >= '0' && cp <= '9')) {
            tokens.push_back(readNumber());
        }
        // Bangla letter → keyword, type, or identifier
        else if (isBanglaLetter(cp)) {
            tokens.push_back(readBanglaWord());
        }
        // ASCII operators and punctuation
        else if (cp < 0x80) {
            tokens.push_back(readOperatorOrPunct());
        }
        // Unknown character
        else {
            std::string unknown = extractUTF8Char();
            tokens.push_back(Token(TokenType::UNKNOWN, unknown, line));
            decodeUTF8Char(); // skip it
        }
    }

    tokens.push_back(Token(TokenType::END_OF_FILE, "", line));
    return tokens;
}