#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenType {
    INT, IF, ELSE, WHILE, PRINT,
    IDENTIFIER, NUMBER,
    PLUS, MINUS, MUL, DIV, ASSIGN,
    EQ, NEQ, LT, GT, LEQ, GEQ,
    SEMICOLON, LPAREN, RPAREN, LBRACE, RBRACE,
    END_OF_FILE, INVALID
};

struct Token {
    TokenType type;
    std::string value;
    int line;

    Token(TokenType t, const std::string& v, int l) : type(t), value(v), line(l) {}
};

// Free function to tokenize input source code into tokens
std::vector<Token> tokenize(const std::string& source);

#endif // LEXER_H
