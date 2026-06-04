#include "parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& toks) : tokens(toks), pos(0) {}

Token Parser::peek() {
    if (pos < tokens.size()) return tokens[pos];
    return Token(TokenType::END_OF_FILE, "", 0);
}

Token Parser::advance() {
    if (pos < tokens.size()) return tokens[pos++];
    throw std::runtime_error("Attempted to read past end of token stream");
}

bool Parser::check(TokenType type) {
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

ASTNodePtr Parser::parseProgram() {
    std::vector<ASTNodePtr> statements;
    while (!check(TokenType::END_OF_FILE)) {
        ASTNodePtr stmt = parseStatement();
        if (!stmt) {
            throw std::runtime_error("Failed to parse statement");
        }
        statements.push_back(stmt);
    }
    return std::make_shared<BlockNode>(statements);
}

ASTNodePtr Parser::parseStatement() {
    if (match(TokenType::INT)) {
        if (!check(TokenType::IDENTIFIER))
            throw std::runtime_error("Expected identifier after int");
        std::string var = advance().value;

        if (!match(TokenType::ASSIGN))
            throw std::runtime_error("Expected '=' after variable name");

        ASTNodePtr expr = parseExpression();
        if (!expr)
            throw std::runtime_error("Expected expression after '='");

        if (!match(TokenType::SEMICOLON))
            throw std::runtime_error("Expected ';' after declaration");

        return std::make_shared<DeclarationNode>(var, expr);
    }

    if (match(TokenType::IDENTIFIER)) {
        std::string var = tokens[pos - 1].value;

        if (!match(TokenType::ASSIGN))
            throw std::runtime_error("Expected '=' after variable name");

        ASTNodePtr expr = parseExpression();
        if (!expr)
            throw std::runtime_error("Expected expression after '='");

        if (!match(TokenType::SEMICOLON))
            throw std::runtime_error("Expected ';' after assignment");

        return std::make_shared<AssignmentNode>(var, expr);
    }

    if (match(TokenType::PRINT)) {
        if (!match(TokenType::LPAREN))
            throw std::runtime_error("Expected '(' after print");

        ASTNodePtr expr = parseExpression();
        if (!expr)
            throw std::runtime_error("Expected expression inside print");

        if (!match(TokenType::RPAREN))
            throw std::runtime_error("Expected ')' after print expression");

        if (!match(TokenType::SEMICOLON))
            throw std::runtime_error("Expected ';' after print statement");

        return std::make_shared<PrintNode>(expr);
    }

    if (match(TokenType::IF)) {
        if (!match(TokenType::LPAREN))
            throw std::runtime_error("Expected '(' after if");

        ASTNodePtr cond = parseExpression();
        if (!cond)
            throw std::runtime_error("Expected condition in if");

        if (!match(TokenType::RPAREN))
            throw std::runtime_error("Expected ')' after if condition");

        ASTNodePtr thenBlock = parseStatement();
        if (!thenBlock)
            throw std::runtime_error("Expected statement after if condition");

        return std::make_shared<IfNode>(cond, thenBlock);
    }

    if (match(TokenType::LBRACE)) {
        std::vector<ASTNodePtr> stmts;
        while (!check(TokenType::RBRACE)) {
            if (check(TokenType::END_OF_FILE))
                throw std::runtime_error("Expected '}' before end of file");
            ASTNodePtr stmt = parseStatement();
            if (!stmt)
                throw std::runtime_error("Failed to parse statement inside block");
            stmts.push_back(stmt);
        }
        match(TokenType::RBRACE);
        return std::make_shared<BlockNode>(stmts);
    }

    throw std::runtime_error("Unknown statement");
}

ASTNodePtr Parser::parseExpression() {
    ASTNodePtr left = parsePrimary();
    if (!left) return nullptr;
    return parseBinaryOp(0, left);
}

ASTNodePtr Parser::parsePrimary() {
    if (match(TokenType::NUMBER)) {
        return std::make_shared<NumberNode>(tokens[pos - 1].value);
    }

    if (match(TokenType::IDENTIFIER)) {
        return std::make_shared<IdentifierNode>(tokens[pos - 1].value);
    }

    if (match(TokenType::LPAREN)) {
        ASTNodePtr expr = parseExpression();
        if (!expr)
            throw std::runtime_error("Expected expression after '('");
        if (!match(TokenType::RPAREN))
            throw std::runtime_error("Expected ')' after expression");
        return expr;
    }

    return nullptr;
}

ASTNodePtr Parser::parseBinaryOp(int parentPrecedence, ASTNodePtr left) {
    while (true) {
        if (peek().type == TokenType::END_OF_FILE) break;

        std::string op = peek().value;
        int precedence = getPrecedence(op);
        if (precedence < parentPrecedence) break;

        advance();

        ASTNodePtr right = parsePrimary();
        if (!right)
            throw std::runtime_error("Failed to parse right-hand side expression");

        right = parseBinaryOp(precedence + 1, right);
        left = std::make_shared<BinaryOpNode>(op, left, right);
    }
    return left;
}

int Parser::getPrecedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == ">" || op == "<" || op == ">=" || op == "<=" || op == "==" || op == "!=") return 0; // add relational ops as needed
    return -1;
}
