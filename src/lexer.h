#ifndef LEXER_H
#define LEXER_H

#include <cstdint>
#include <string>
#include <vector>
#include "token.h"

using namespace std;

class Lexer {
public:
    Lexer(const string& source);
    vector<Token> tokenize();

private:
    string source;
    int pos;
    int line;

    // UTF-8 helpers
    uint32_t decodeUTF8Char();          // decode one Unicode codepoint at current pos, advance pos
    uint32_t peekUTF8Char();            // peek without advancing
    string extractUTF8Char();      // extract raw UTF-8 bytes of one char at current pos
    int utf8CharLen(unsigned char byte); // how many bytes this UTF-8 char uses

    // Character classification
    bool isBanglaDigit(uint32_t cp);    // U+09E6 to U+09EF
    bool isBanglaLetter(uint32_t cp);   // U+0980 to U+09FF (excluding digits)
    bool isAtEnd();

    // Tokenizing helpers
    void skipWhitespace();
    Token readNumber();
    Token readBanglaWord();             // keywords, types, or identifiers
    Token readOperatorOrPunct();

    // Bangla digit to integer value
    int banglaDigitToInt(uint32_t cp);
};

#endif
