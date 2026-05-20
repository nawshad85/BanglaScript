#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "codegen.h"

// --- AST Printer (to visualize the parse tree) ---

void printExpr(std::ofstream& out, ExprNode* node, const std::string& indent);

void printExpr(std::ofstream& out, ExprNode* node, const std::string& indent) {
    if (!node) {
        out << indent << "[null]" << "\n";
        return;
    }

    // Number literal
    if (auto* num = dynamic_cast<NumberLiteralNode*>(node)) {
        out << indent << "[Number] " << num->value;
        if (num->isFloat) out << " (float)";
        out << "\n";
        return;
    }

    // Identifier
    if (auto* id = dynamic_cast<IdentifierNode*>(node)) {
        out << indent << "[Identifier] " << id->name << "\n";
        return;
    }

    // Binary expression
    if (auto* bin = dynamic_cast<BinaryExprNode*>(node)) {
        out << indent << "[BinaryExpr] " << bin->op << "\n";
        printExpr(out, bin->left.get(), indent + "  |-- ");
        printExpr(out, bin->right.get(), indent + "  |-- ");
        return;
    }

    out << indent << "[Unknown Node]" << "\n";
}

void printAST(std::ofstream& out, ProgramNode* program) {
    for (auto& stmt : program->statements) {
        // Declaration
        if (auto* decl = dynamic_cast<DeclarationNode*>(stmt.get())) {
            out << "[Declaration] type: " << decl->typeName
                << ", var: " << decl->varName << "\n";
            printExpr(out, decl->initializer.get(), "  +-- ");
            out << "\n";
            continue;
        }

        // Print statement
        if (auto* print = dynamic_cast<PrintNode*>(stmt.get())) {
            out << "[Print]" << "\n";
            printExpr(out, print->expression.get(), "  +-- ");
            out << "\n";
            continue;
        }

        // If-else statement
        if (auto* ifElse = dynamic_cast<IfElseNode*>(stmt.get())) {
            out << "[IfElse]" << "\n";
            out << "  Condition:" << "\n";
            printExpr(out, ifElse->condition.get(), "    +-- ");
            out << "  If-body:" << "\n";
            for (auto& s : ifElse->ifBody) {
                if (auto* d = dynamic_cast<DeclarationNode*>(s.get())) {
                    out << "    [Declaration] type: " << d->typeName
                        << ", var: " << d->varName << "\n";
                    printExpr(out, d->initializer.get(), "      +-- ");
                } else if (auto* p = dynamic_cast<PrintNode*>(s.get())) {
                    out << "    [Print]" << "\n";
                    printExpr(out, p->expression.get(), "      +-- ");
                }
            }
            if (!ifElse->elseBody.empty()) {
                out << "  Else-body:" << "\n";
                for (auto& s : ifElse->elseBody) {
                    if (auto* d = dynamic_cast<DeclarationNode*>(s.get())) {
                        out << "    [Declaration] type: " << d->typeName
                            << ", var: " << d->varName << "\n";
                        printExpr(out, d->initializer.get(), "      +-- ");
                    } else if (auto* p = dynamic_cast<PrintNode*>(s.get())) {
                        out << "    [Print]" << "\n";
                        printExpr(out, p->expression.get(), "      +-- ");
                    }
                }
            }
            out << "\n";
            continue;
        }

        // While loop statement
        if (auto* whileLoop = dynamic_cast<WhileLoopNode*>(stmt.get())) {
            out << "[WhileLoop]" << "\n";
            out << "  Condition:" << "\n";
            printExpr(out, whileLoop->condition.get(), "    +-- ");
            out << "  Body:" << "\n";
            for (auto& s : whileLoop->body) {
                if (auto* d = dynamic_cast<DeclarationNode*>(s.get())) {
                    out << "    [Declaration] type: " << d->typeName
                        << ", var: " << d->varName << "\n";
                    printExpr(out, d->initializer.get(), "      +-- ");
                } else if (auto* p = dynamic_cast<PrintNode*>(s.get())) {
                    out << "    [Print]" << "\n";
                    printExpr(out, p->expression.get(), "      +-- ");
                }
            }
            out << "\n";
            continue;
        }

        // Assignment statement
        if (auto* assign = dynamic_cast<AssignmentNode*>(stmt.get())) {
            out << "[Assignment] var: " << assign->varName << "\n";
            printExpr(out, assign->value.get(), "  +-- ");
            out << "\n";
            continue;
        }

        out << "[Unknown Statement]" << "\n\n";
    }
}

// --- Main ---

int main(int argc, char* argv[]) {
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

    // Open output file (UTF-8 with BOM)
    std::ofstream out("output.txt", std::ios::binary);
    out << "\xEF\xBB\xBF";

    // --- LEXER ---
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    out << "========== LEXER OUTPUT ==========" << "\n";
    for (const Token& tok : tokens) {
        out << "Line " << tok.line
            << "  |  " << tokenTypeToString(tok.type)
            << "  |  " << tok.value
            << "\n";
    }
    out << "Total tokens: " << tokens.size() << "\n";
    out << "\n";

    // --- PARSER ---
    Parser parser(tokens);
    auto program = parser.parseProgram();

    out << "========== AST OUTPUT ==========" << "\n\n";
    if (program) {
        printAST(out, program.get());
    }
    out << "==================================" << "\n\n";

    // --- SYMBOL TABLE ---
    out << "========== SYMBOL TABLE ==========" << "\n";
    const auto& symbols = parser.getSymbolTable().getAllSymbols();
    if (symbols.empty()) {
        out << "  (empty)" << "\n";
    } else {
        out << "  Name          | Type          | Line" << "\n";
        out << "  ------------- | ------------- | ----" << "\n";
        for (const auto& pair : symbols) {
            const auto& sym = pair.second;
            out << "  " << sym.name
                << "  |  " << sym.type
                << "  |  " << sym.lineDeclared << "\n";
        }
    }
    out << "==================================" << "\n\n";

    // --- SEMANTIC ANALYSIS (Type Checking) ---
    SymbolTable symTable = parser.getSymbolTable();
    SemanticAnalyzer semantic(symTable);
    if (program) {
        semantic.analyze(program.get());
    }

    // --- ERROR SUMMARY (Parser + Semantic errors combined) ---
    int totalErrors = parser.getErrorCount() + semantic.getErrorCount();

    out << "========== ERROR SUMMARY ==========" << "\n";
    if (totalErrors == 0) {
        out << "No errors found. Compilation successful!" << "\n";
    } else {
        out << "Found " << totalErrors << " error(s):" << "\n\n";

        // Parser errors (syntax)
        for (const std::string& err : parser.getErrors()) {
            out << "  >> " << err << "\n";
        }

        // Semantic errors (type)
        for (const std::string& err : semantic.getErrors()) {
            out << "  >> " << err << "\n";
        }
    }
    out << "===================================" << "\n\n";

    // --- CODE GENERATION ---
    if (totalErrors == 0 && program) {
        CodeGenerator codegen;
        codegen.generate(program.get());

        out << "========== GENERATED PYTHON ==========" << "\n";
        out << codegen.getOutput();
        out << "======================================" << "\n";

        codegen.writeToFile("output.py");
        std::cout << "Code generation successful! Python code written to output.py" << std::endl;
    } else {
        std::cout << "Code generation skipped due to errors." << std::endl;
    }

    out.close();

    std::cout << "Compiler output written to output.txt" << std::endl;

    return 0;
}