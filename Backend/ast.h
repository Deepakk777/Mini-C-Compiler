#ifndef AST_H
#define AST_H

#include <string>
#include <memory>
#include <vector>

enum class ASTNodeType {
    PROGRAM, BLOCK, DECLARATION, ASSIGNMENT, PRINT, IF, WHILE, BINARY_OP, NUMBER, IDENTIFIER
};

struct ASTNode {
    ASTNodeType type;
    virtual ~ASTNode() = default;
};

using ASTNodePtr = std::shared_ptr<ASTNode>;

struct NumberNode : ASTNode {
    std::string value;
    NumberNode(const std::string& val) : value(val) { type = ASTNodeType::NUMBER; }
};

struct IdentifierNode : ASTNode {
    std::string name;
    IdentifierNode(const std::string& n) : name(n) { type = ASTNodeType::IDENTIFIER; }
};

struct BinaryOpNode : ASTNode {
    std::string op;
    ASTNodePtr left, right;
    BinaryOpNode(const std::string& o, ASTNodePtr l, ASTNodePtr r)
        : op(o), left(l), right(r) {
        type = ASTNodeType::BINARY_OP;
    }
};

struct DeclarationNode : ASTNode {
    std::string varName;
    ASTNodePtr expr;
    DeclarationNode(const std::string& name, ASTNodePtr e)
        : varName(name), expr(e) {
        type = ASTNodeType::DECLARATION;
    }
};

struct AssignmentNode : ASTNode {
    std::string varName;
    ASTNodePtr expr;
    AssignmentNode(const std::string& name, ASTNodePtr e)
        : varName(name), expr(e) {
        type = ASTNodeType::ASSIGNMENT;
    }
};

struct PrintNode : ASTNode {
    ASTNodePtr expr;
    PrintNode(ASTNodePtr e) : expr(e) { type = ASTNodeType::PRINT; }
};

struct IfNode : ASTNode {
    ASTNodePtr condition;
    ASTNodePtr thenBlock;
    IfNode(ASTNodePtr cond, ASTNodePtr thenB)
        : condition(cond), thenBlock(thenB) {
        type = ASTNodeType::IF;
    }
};

struct BlockNode : ASTNode {
    std::vector<ASTNodePtr> statements;
    BlockNode(const std::vector<ASTNodePtr>& stmts) : statements(stmts) {
        type = ASTNodeType::BLOCK;
    }
};

#endif
