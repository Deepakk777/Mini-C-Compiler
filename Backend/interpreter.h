#pragma once
#include "ast.h"
#include <unordered_map>
#include <string>
#include <memory>

class Interpreter {
public:
void interpret(ASTNodePtr node);

private:
std::unordered_map<std::string, int> variables;
void execStatement(ASTNodePtr node);
int evalExpression(ASTNodePtr node);
};
