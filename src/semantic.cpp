#include "semantic.h"
#include <iostream>

SemanticAnalyzer::SemanticAnalyzer(SymbolTable& symbolTable)
    : symbolTable(symbolTable), errorCount(0) {}

// Analyze the entire program by walking each statement
void SemanticAnalyzer::analyze(ProgramNode* program) {
    if (!program) return;

    for (auto& stmt : program->statements) {
        analyzeStatement(stmt.get());
    }
}

// Dispatch to the correct statement analyzer
void SemanticAnalyzer::analyzeStatement(StmtNode* stmt) {
    if (!stmt) return;

    if (auto* decl = dynamic_cast<DeclarationNode*>(stmt)) {
        analyzeDeclaration(decl);
    } else if (auto* print = dynamic_cast<PrintNode*>(stmt)) {
        analyzePrint(print);
    } else if (auto* ifElse = dynamic_cast<IfElseNode*>(stmt)) {
        analyzeIfElse(ifElse);
    } else if (auto* whileLoop = dynamic_cast<WhileLoopNode*>(stmt)) {
        analyzeWhileLoop(whileLoop);
    } else if (auto* assign = dynamic_cast<AssignmentNode*>(stmt)) {
        analyzeAssignment(assign);
    }
}

// Check the condition and analyze both branches
void SemanticAnalyzer::analyzeIfElse(IfElseNode* ifElse) {
    if (!ifElse) return;

    // Check the condition expression is valid
    if (ifElse->condition) {
        inferType(ifElse->condition.get());
    }

    // Analyze all statements in the if-body
    for (auto& stmt : ifElse->ifBody) {
        analyzeStatement(stmt.get());
    }

    // Analyze all statements in the else-body
    for (auto& stmt : ifElse->elseBody) {
        analyzeStatement(stmt.get());
    }
}

// Check the condition and analyze loop body
void SemanticAnalyzer::analyzeWhileLoop(WhileLoopNode* whileLoop) {
    if (!whileLoop) return;

    if (whileLoop->condition) {
        inferType(whileLoop->condition.get());
    }

    for (auto& stmt : whileLoop->body) {
        analyzeStatement(stmt.get());
    }
}

// Check the assignment expression is valid
void SemanticAnalyzer::analyzeAssignment(AssignmentNode* assign) {
    if (!assign || !assign->value) return;
    inferType(assign->value.get());
}

// Check that declared type matches the initializer expression type
void SemanticAnalyzer::analyzeDeclaration(DeclarationNode* decl) {
    if (!decl || !decl->initializer) return;

    std::string declaredType = decl->typeName;
    std::string exprType = inferType(decl->initializer.get());

    if (exprType == "unknown") return;

    // সংখ্যা (int) variable assigned a দশমিক (float) expression
    if (declaredType == "\xe0\xa6\xb8\xe0\xa6\x82\xe0\xa6\x96\xe0\xa7\x8d\xe0\xa6\xaf\xe0\xa6\xbe" &&
        exprType == "\xe0\xa6\xa6\xe0\xa6\xb6\xe0\xa6\xae\xe0\xa6\xbf\xe0\xa6\x95") {
        reportError("Line " + std::to_string(decl->line) +
                    ": Type mismatch - cannot assign float expression to integer variable '" +
                    decl->varName + "'");
    }
}

// Check that the print expression has a valid type
void SemanticAnalyzer::analyzePrint(PrintNode* print) {
    if (!print || !print->expression) return;

    std::string exprType = inferType(print->expression.get());
    if (exprType == "unknown") {
        reportError("Line " + std::to_string(print->line) +
                    ": Cannot determine type of expression in print statement");
    }
}

// Infer the type of an expression
// Returns the Bangla type string or "unknown"
std::string SemanticAnalyzer::inferType(ExprNode* expr) {
    if (!expr) return "unknown";

    // Number literal — check isFloat flag
    if (auto* num = dynamic_cast<NumberLiteralNode*>(expr)) {
        if (num->isFloat) {
            return "\xe0\xa6\xa6\xe0\xa6\xb6\xe0\xa6\xae\xe0\xa6\xbf\xe0\xa6\x95"; // দশমিক
        } else {
            return "\xe0\xa6\xb8\xe0\xa6\x82\xe0\xa6\x96\xe0\xa7\x8d\xe0\xa6\xaf\xe0\xa6\xbe"; // সংখ্যা
        }
    }

    // Identifier — look up in symbol table
    if (auto* id = dynamic_cast<IdentifierNode*>(expr)) {
        SymbolInfo* info = symbolTable.lookup(id->name);
        if (info) {
            return info->type;
        }
        return "unknown";
    }

    // Binary expression — determine result type
    if (auto* bin = dynamic_cast<BinaryExprNode*>(expr)) {
        std::string leftType = inferType(bin->left.get());
        std::string rightType = inferType(bin->right.get());

        if (leftType == "unknown" || rightType == "unknown") {
            return "unknown";
        }

        // If either operand is float, result is float
        std::string floatType = "\xe0\xa6\xa6\xe0\xa6\xb6\xe0\xa6\xae\xe0\xa6\xbf\xe0\xa6\x95"; // দশমিক
        if (leftType == floatType || rightType == floatType) {
            return floatType;
        }

        // Both are int → result is int
        return "\xe0\xa6\xb8\xe0\xa6\x82\xe0\xa6\x96\xe0\xa7\x8d\xe0\xa6\xaf\xe0\xa6\xbe"; // সংখ্যা
    }

    return "unknown";
}

void SemanticAnalyzer::reportError(const std::string& msg) {
    errorCount++;
    errors.push_back("Type Error (" + msg + ")");
    std::cerr << "Type Error (" << msg << ")" << std::endl;
}

int SemanticAnalyzer::getErrorCount() const {
    return errorCount;
}

const std::vector<std::string>& SemanticAnalyzer::getErrors() const {
    return errors;
}