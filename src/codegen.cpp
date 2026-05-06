#include "codegen.h"
#include <fstream>
#include <iostream>

CodeGenerator::CodeGenerator() {}

// Walk the AST and generate Python code for each statement
void CodeGenerator::generate(ProgramNode* program) {
    if (!program) return;

    for (auto& stmt : program->statements) {
        generateStatement(stmt.get());
    }
}

// Dispatch to the correct statement generator
void CodeGenerator::generateStatement(StmtNode* stmt) {
    if (!stmt) return;

    if (auto* decl = dynamic_cast<DeclarationNode*>(stmt)) {
        generateDeclaration(decl);
    } else if (auto* print = dynamic_cast<PrintNode*>(stmt)) {
        generatePrint(print);
    }
}

// ধরি সংখ্যা ক = ১০;  →  ক = 10
void CodeGenerator::generateDeclaration(DeclarationNode* decl) {
    if (!decl) return;

    output << decl->varName << " = " << generateExpression(decl->initializer.get()) << "\n";
}

// দেখাও(ফল);  →  print(ফল)
void CodeGenerator::generatePrint(PrintNode* print) {
    if (!print) return;

    output << "print(" << generateExpression(print->expression.get()) << ")\n";
}

// Generate a Python expression string from an ExprNode
std::string CodeGenerator::generateExpression(ExprNode* expr) {
    if (!expr) return "";

    // Number literal — emit the value directly
    if (auto* num = dynamic_cast<NumberLiteralNode*>(expr)) {
        return num->value;
    }

    // Identifier — keep Bangla variable name as-is
    if (auto* id = dynamic_cast<IdentifierNode*>(expr)) {
        return id->name;
    }

    // Binary expression — (left op right)
    if (auto* bin = dynamic_cast<BinaryExprNode*>(expr)) {
        std::string left = generateExpression(bin->left.get());
        std::string right = generateExpression(bin->right.get());
        return left + " " + bin->op + " " + right;
    }

    return "";
}

// Return all generated Python code as a string
std::string CodeGenerator::getOutput() const {
    return output.str();
}

// Write generated Python code to a .py file
bool CodeGenerator::writeToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot write to '" << filename << "'" << std::endl;
        return false;
    }

    file << output.str();
    file.close();
    return true;
}