#include "semantic.h"
#include <iostream>

void SemanticAnalyzer::analyze(const ASTNodePtr& node) {
    symbolTable.clear(); // clear symbol table before new analysis
    analyzeNode(node);
}

void SemanticAnalyzer::analyzeNode(const ASTNodePtr& node) {
    if (!node) return;

    switch (node->type) {
        case ASTNodeType::PROGRAM:
        case ASTNodeType::BLOCK: {
            auto block = std::dynamic_pointer_cast<BlockNode>(node);
            analyzeBlock(block->statements);
            break;
        }
        case ASTNodeType::DECLARATION: {
            auto decl = std::dynamic_pointer_cast<DeclarationNode>(node);
            analyzeDeclaration(decl);
            break;
        }
        case ASTNodeType::ASSIGNMENT: {
            auto assign = std::dynamic_pointer_cast<AssignmentNode>(node);
            analyzeAssignment(assign);
            break;
        }
        case ASTNodeType::IDENTIFIER: {
            auto id = std::dynamic_pointer_cast<IdentifierNode>(node);
            analyzeIdentifier(id);
            break;
        }
        case ASTNodeType::BINARY_OP: {
            auto binOp = std::dynamic_pointer_cast<BinaryOpNode>(node);
            analyzeBinaryOp(binOp);
            break;
        }
        case ASTNodeType::PRINT: {
            auto printNode = std::dynamic_pointer_cast<PrintNode>(node);
            analyzePrint(printNode);
            break;
        }
        case ASTNodeType::IF: {
            auto ifNode = std::dynamic_pointer_cast<IfNode>(node);
            analyzeIf(ifNode);
            break;
        }
        default:
            // For nodes like NUMBER, nothing to check
            break;
    }
}

void SemanticAnalyzer::analyzeBlock(const std::vector<ASTNodePtr>& statements) {
    for (auto& stmt : statements) {
        analyzeNode(stmt);
    }
}

void SemanticAnalyzer::analyzeDeclaration(const std::shared_ptr<DeclarationNode>& decl) {
    if (symbolTable.find(decl->varName) != symbolTable.end()) {
        throw std::runtime_error("Semantic error: variable '" + decl->varName + "' already declared");
    }
    symbolTable[decl->varName] = true;
    analyzeNode(decl->expr);
}

void SemanticAnalyzer::analyzeAssignment(const std::shared_ptr<AssignmentNode>& assign) {
    if (symbolTable.find(assign->varName) == symbolTable.end()) {
        throw std::runtime_error("Semantic error: variable '" + assign->varName + "' used before declaration");
    }
    analyzeNode(assign->expr);
}

void SemanticAnalyzer::analyzeIdentifier(const std::shared_ptr<IdentifierNode>& id) {
    if (symbolTable.find(id->name) == symbolTable.end()) {
        throw std::runtime_error("Semantic error: variable '" + id->name + "' used before declaration");
    }
}

void SemanticAnalyzer::analyzeBinaryOp(const std::shared_ptr<BinaryOpNode>& binOp) {
    analyzeNode(binOp->left);
    analyzeNode(binOp->right);
}

void SemanticAnalyzer::analyzePrint(const std::shared_ptr<PrintNode>& printNode) {
    analyzeNode(printNode->expr);
}

void SemanticAnalyzer::analyzeIf(const std::shared_ptr<IfNode>& ifNode) {
    analyzeNode(ifNode->condition);
    analyzeNode(ifNode->thenBlock);
}
