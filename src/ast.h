#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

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
    std::string value;   // converted value as string, e.g. "10", "3.14"
    bool isFloat;        // true if দশমিক, false if সংখ্যা

    NumberLiteralNode(const std::string& value, bool isFloat, int line)
        : ExprNode(line), value(value), isFloat(isFloat) {}
};

// Identifier (variable reference): ক, খ, ফল
struct IdentifierNode : ExprNode {
    std::string name;    // the Bangla variable name

    IdentifierNode(const std::string& name, int line)
        : ExprNode(line), name(name) {}
};

// Binary expression: ক + খ, ফল * ২
struct BinaryExprNode : ExprNode {
    std::unique_ptr<ExprNode> left;
    std::string op;      // "+", "-", "*", "/"
    std::unique_ptr<ExprNode> right;

    BinaryExprNode(std::unique_ptr<ExprNode> left, const std::string& op,
                   std::unique_ptr<ExprNode> right, int line)
        : ExprNode(line), left(std::move(left)), op(op), right(std::move(right)) {}
};

// ---- Statement Nodes ----

struct StmtNode : ASTNode {
    StmtNode(int line) : ASTNode(line) {}
};

// Variable declaration: ধরি সংখ্যা ক = ১০;
struct DeclarationNode : StmtNode {
    std::string typeName;                  // "সংখ্যা" or "দশমিক"
    std::string varName;                   // the Bangla variable name
    std::unique_ptr<ExprNode> initializer; // the right-hand side expression

    DeclarationNode(const std::string& typeName, const std::string& varName,
                    std::unique_ptr<ExprNode> initializer, int line)
        : StmtNode(line), typeName(typeName), varName(varName),
          initializer(std::move(initializer)) {}
};

// Print statement: দেখাও(ফল);
struct PrintNode : StmtNode {
    std::unique_ptr<ExprNode> expression;  // what to print

    PrintNode(std::unique_ptr<ExprNode> expression, int line)
        : StmtNode(line), expression(std::move(expression)) {}
};

// Assignment statement: ক = ক - ১;
struct AssignmentNode : StmtNode {
    std::string varName;
    std::unique_ptr<ExprNode> value;

    AssignmentNode(const std::string& varName, std::unique_ptr<ExprNode> value, int line)
        : StmtNode(line), varName(varName), value(std::move(value)) {}
};

// If-else statement: যদি (condition) { ... } নাহলে { ... }
struct IfElseNode : StmtNode {
    std::unique_ptr<ExprNode> condition;                     
    std::vector<std::unique_ptr<StmtNode>> ifBody;           
    std::vector<std::unique_ptr<StmtNode>> elseBody;        

    IfElseNode(std::unique_ptr<ExprNode> condition,
               std::vector<std::unique_ptr<StmtNode>> ifBody,
               std::vector<std::unique_ptr<StmtNode>> elseBody, int line)
        : StmtNode(line), condition(std::move(condition)),
          ifBody(std::move(ifBody)), elseBody(std::move(elseBody)) {}
};

// While loop statement: যতক্ষণ (condition) { ... }
struct WhileLoopNode : StmtNode {
    std::unique_ptr<ExprNode> condition;
    std::vector<std::unique_ptr<StmtNode>> body;

    WhileLoopNode(std::unique_ptr<ExprNode> condition,
                  std::vector<std::unique_ptr<StmtNode>> body, int line)
        : StmtNode(line), condition(std::move(condition)),
          body(std::move(body)) {}
};

// ---- Program Node (root) ----

struct ProgramNode : ASTNode {
    std::vector<std::unique_ptr<StmtNode>> statements;

    ProgramNode(int line) : ASTNode(line) {}
};

#endif