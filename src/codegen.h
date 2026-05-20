#ifndef CODEGEN_H
#define CODEGEN_H

#include <string>
#include <sstream>
#include "ast.h"

class CodeGenerator {
public:
    CodeGenerator();

    void generate(ProgramNode* program);

    std::string getOutput() const;

    bool writeToFile(const std::string& filename);

private:
    std::ostringstream output;
    int indentLevel;

    std::string getIndent() const;

    void generateStatement(StmtNode* stmt);
    void generateDeclaration(DeclarationNode* decl);
    void generatePrint(PrintNode* print);
    void generateIfElse(IfElseNode* ifElse);

    std::string generateExpression(ExprNode* expr);
};

#endif
