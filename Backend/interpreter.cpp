#include "interpreter.h"
#include "ast.h"
#include <iostream>
#include <stdexcept>
#include <memory>

void Interpreter::interpret(ASTNodePtr node) {
    if (node->type != ASTNodeType::PROGRAM && node->type != ASTNodeType::BLOCK) {
        throw std::runtime_error("Expected PROGRAM or BLOCK node at top level");
    }
    // Program or Block contains statements
    std::vector<ASTNodePtr> statements;
    if (node->type == ASTNodeType::PROGRAM) {
        auto blockNode = std::dynamic_pointer_cast<BlockNode>(node);
        if (!blockNode) throw std::runtime_error("PROGRAM node missing BlockNode");
        statements = blockNode->statements;
    } else if (node->type == ASTNodeType::BLOCK) {
        auto blockNode = std::dynamic_pointer_cast<BlockNode>(node);
        if (!blockNode) throw std::runtime_error("BLOCK node invalid");
        statements = blockNode->statements;
    }

    for (const auto& stmt : statements) {
        execStatement(stmt);
    }
}

void Interpreter::execStatement(ASTNodePtr node) {
    switch (node->type) {
        case ASTNodeType::ASSIGNMENT: {
            auto assignNode = std::dynamic_pointer_cast<AssignmentNode>(node);
            if (!assignNode) throw std::runtime_error("Invalid Assignment node");
            int val = evalExpression(assignNode->expr);
            variables[assignNode->varName] = val;
            break;
        }
        case ASTNodeType::DECLARATION: {
            auto declNode = std::dynamic_pointer_cast<DeclarationNode>(node);
            if (!declNode) throw std::runtime_error("Invalid Declaration node");
            int val = evalExpression(declNode->expr);
            variables[declNode->varName] = val;
            break;
        }
        case ASTNodeType::PRINT: {
            auto printNode = std::dynamic_pointer_cast<PrintNode>(node);
            if (!printNode) throw std::runtime_error("Invalid Print node");
            int val = evalExpression(printNode->expr);
            std::cout << val << std::endl;
            break;
        }
        case ASTNodeType::IF: {
            auto ifNode = std::dynamic_pointer_cast<IfNode>(node);
            if (!ifNode) throw std::runtime_error("Invalid If node");
            int cond = evalExpression(ifNode->condition);
            if (cond) {
                interpret(ifNode->thenBlock);
            }
            break;
        }
        case ASTNodeType::BLOCK: {
            auto blockNode = std::dynamic_pointer_cast<BlockNode>(node);
            if (!blockNode) throw std::runtime_error("Invalid Block node");
            for (const auto& stmt : blockNode->statements) {
                execStatement(stmt);
            }
            break;
        }
        default:
            throw std::runtime_error("Unknown or unsupported statement node type");
    }
}

int Interpreter::evalExpression(ASTNodePtr node) {
    switch (node->type) {
        case ASTNodeType::NUMBER: {
            auto numNode = std::dynamic_pointer_cast<NumberNode>(node);
            if (!numNode) throw std::runtime_error("Invalid Number node");
            return std::stoi(numNode->value);
        }
        case ASTNodeType::IDENTIFIER: {
            auto idNode = std::dynamic_pointer_cast<IdentifierNode>(node);
            if (!idNode) throw std::runtime_error("Invalid Identifier node");
            auto it = variables.find(idNode->name);
            if (it == variables.end()) {
                throw std::runtime_error("Undeclared variable: " + idNode->name);
            }
            return it->second;
        }
        case ASTNodeType::BINARY_OP: {
            auto binNode = std::dynamic_pointer_cast<BinaryOpNode>(node);
            if (!binNode) throw std::runtime_error("Invalid BinaryOp node");
            int left = evalExpression(binNode->left);
            int right = evalExpression(binNode->right);
            const std::string& op = binNode->op;
            if (op == "+") return left + right;
            if (op == "-") return left - right;
            if (op == "*") return left * right;
            if (op == "/") return left / right;
            if (op == ">") return left > right;
            if (op == "<") return left < right;
            if (op == "==") return left == right;
            throw std::runtime_error("Unknown operator: " + op);
        }
        default:
            throw std::runtime_error("Unknown expression node type");
    }
}
