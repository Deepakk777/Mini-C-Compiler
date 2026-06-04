#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"
#include <vector>
#include <stdexcept>

class Parser {
    std::vector<Token> tokens;
    size_t pos;

public:
    Parser(const std::vector<Token>& toks);

    ASTNodePtr parseProgram();
    ASTNodePtr parseStatement();
    ASTNodePtr parseExpression();
    ASTNodePtr parsePrimary();
    ASTNodePtr parseBinaryOp(int parentPrecedence, ASTNodePtr left);
    int getPrecedence(const std::string& op);

private:
    Token peek();
    Token advance();
    bool match(TokenType type);
    bool check(TokenType type);
};

#endif
