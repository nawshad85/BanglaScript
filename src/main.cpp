#include <iostream>
#include <fstream>
#include <sstream>
// #include <windows.h>
#include "lexer.h"

int main(int argc, char* argv[]) {
    // SetConsoleOutputCP(CP_UTF8);

    if (argc < 2) {
        std::cout << "Usage: banglascript <filename.bscript>" << std::endl;
        return 1;
    }

    // Read the source file
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cout << "Error: Cannot open file '" << argv[1] << "'" << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    file.close();

    // --- LEXER ---
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    // Write output to a UTF-8 file directly (avoids PowerShell encoding issues)
    std::ofstream out("output.txt", std::ios::binary);

    // Write UTF-8 BOM so editors detect encoding correctly
    out << "\xEF\xBB\xBF";

    out << "========== LEXER OUTPUT ==========" << "\n";

    for (const Token& tok : tokens) {
        out << "Line " << tok.line
            << "  |  " << tokenTypeToString(tok.type)
            << "  |  " << tok.value
            << "\n";
    }

    out << "==================================" << "\n";
    out << "Total tokens: " << tokens.size() << "\n";
    out.close();

    std::cout << "Output written to output.txt" << std::endl;

    return 0;
}
