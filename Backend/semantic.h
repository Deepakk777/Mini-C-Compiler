#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include <unordered_map>
#include <string>
#include <stdexcept>

class SemanticAnalyzer {
    // Simple symbol table for variable declarations: varName -> declared?
    std::unordered_map<std::string, bool> symbolTable;

public:
    void analyze(const ASTNodePtr& node);

private:
    void analyzeNode(const ASTNodePtr& node);

    void analyzeBlock(const std::vector<ASTNodePtr>& statements);

    void analyzeDeclaration(const std::shared_ptr<DeclarationNode>& decl);
    void analyzeAssignment(const std::shared_ptr<AssignmentNode>& assign);
    void analyzeIdentifier(const std::shared_ptr<IdentifierNode>& id);
    void analyzeBinaryOp(const std::shared_ptr<BinaryOpNode>& binOp);
    void analyzePrint(const std::shared_ptr<PrintNode>& printNode);
    void analyzeIf(const std::shared_ptr<IfNode>& ifNode);
};

#endif
