#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

using namespace std;

// Forward declarations
struct ASTNode;
struct ExprNode;

// ---- Base Node ----

struct ASTNode {
    int line;
    ASTNode(int line) : line(line) {}
    virtual ~ASTNode() = default;
};

// ---- Expression Nodes ----

struct ExprNode : ASTNode {
    ExprNode(int line) : ASTNode(line) {}
};

// Number literal: ১০, ৩.১৪
struct NumberLiteralNode : ExprNode {
    string value;   // converted value as string, e.g. "10", "3.14"
    bool isFloat;        // true if দশমিক, false if সংখ্যা

    NumberLiteralNode(const string& value, bool isFloat, int line)
        : ExprNode(line), value(value), isFloat(isFloat) {}
};

// Identifier (variable reference): ক, খ, ফল
struct IdentifierNode : ExprNode {
    string name;    // the Bangla variable name

    IdentifierNode(const string& name, int line)
        : ExprNode(line), name(name) {}
};

// Binary expression: ক + খ, ফল * ২
struct BinaryExprNode : ExprNode {
    unique_ptr<ExprNode> left;
    string op;      // "+", "-", "*", "/"
    unique_ptr<ExprNode> right;

    BinaryExprNode(unique_ptr<ExprNode> left, const string& op,
                   unique_ptr<ExprNode> right, int line)
        : ExprNode(line), left(move(left)), op(op), right(move(right)) {}
};

// ---- Statement Nodes ----

struct StmtNode : ASTNode {
    StmtNode(int line) : ASTNode(line) {}
};

// Variable declaration: ধরি সংখ্যা ক = ১০;
struct DeclarationNode : StmtNode {
    string typeName;                  // "সংখ্যা" or "দশমিক"
    string varName;                   // the Bangla variable name
    unique_ptr<ExprNode> initializer; // the right-hand side expression

    DeclarationNode(const string& typeName, const string& varName,
                    unique_ptr<ExprNode> initializer, int line)
        : StmtNode(line), typeName(typeName), varName(varName),
          initializer(move(initializer)) {}
};

// Print statement: দেখাও(ফল);
struct PrintNode : StmtNode {
    unique_ptr<ExprNode> expression;  // what to print

    PrintNode(unique_ptr<ExprNode> expression, int line)
        : StmtNode(line), expression(move(expression)) {}
};

// ---- Program Node (root) ----

struct ProgramNode : ASTNode {
    vector<unique_ptr<StmtNode>> statements;

    ProgramNode(int line) : ASTNode(line) {}
};

#endif

