#include "lexer.h"
#include <cctype>
#include <unordered_map>

static std::unordered_map<std::string, TokenType> keywords = {
    {"int", TokenType::INT},
    {"if", TokenType::IF},
    {"else", TokenType::ELSE},
    {"while", TokenType::WHILE},
    {"print", TokenType::PRINT}
};

static void skipWhitespace(const std::string& src, size_t& i, int& line) {
    while (i < src.size()) {
        if (isspace(src[i])) {
            if (src[i] == '\n') ++line;
            ++i;
        } else {
            break;
        }
    }
}

std::vector<Token> tokenize(const std::string& source) {
    std::vector<Token> tokens;
    size_t i = 0;
    int line = 1;

    while (i < source.length()) {
        skipWhitespace(source, i, line);

        if (i >= source.length()) break;

        char c = source[i];

        if (isalpha(c) || c == '_') {
            size_t start = i;
            while (isalnum(source[i]) || source[i] == '_') ++i;
            std::string word = source.substr(start, i - start);
            TokenType type = keywords.count(word) ? keywords[word] : TokenType::IDENTIFIER;
            tokens.emplace_back(type, word, line);
        } else if (isdigit(c)) {
            size_t start = i;
            while (isdigit(source[i])) ++i;
            std::string number = source.substr(start, i - start);
            tokens.emplace_back(TokenType::NUMBER, number, line);
        } else {
            switch (c) {
                case '+': tokens.emplace_back(TokenType::PLUS, "+", line); ++i; break;
                case '-': tokens.emplace_back(TokenType::MINUS, "-", line); ++i; break;
                case '*': tokens.emplace_back(TokenType::MUL, "*", line); ++i; break;
                case '/': tokens.emplace_back(TokenType::DIV, "/", line); ++i; break;
                case '=':
                    if (source[i+1] == '=') { tokens.emplace_back(TokenType::EQ, "==", line); i += 2; }
                    else { tokens.emplace_back(TokenType::ASSIGN, "=", line); ++i; }
                    break;
                case '!':
                    if (source[i+1] == '=') { tokens.emplace_back(TokenType::NEQ, "!=", line); i += 2; }
                    else { tokens.emplace_back(TokenType::INVALID, "!", line); ++i; }
                    break;
                case '<':
                    if (source[i+1] == '=') { tokens.emplace_back(TokenType::LEQ, "<=", line); i += 2; }
                    else { tokens.emplace_back(TokenType::LT, "<", line); ++i; }
                    break;
                case '>':
                    if (source[i+1] == '=') { tokens.emplace_back(TokenType::GEQ, ">=", line); i += 2; }
                    else { tokens.emplace_back(TokenType::GT, ">", line); ++i; }
                    break;
                case ';': tokens.emplace_back(TokenType::SEMICOLON, ";", line); ++i; break;
                case '(': tokens.emplace_back(TokenType::LPAREN, "(", line); ++i; break;
                case ')': tokens.emplace_back(TokenType::RPAREN, ")", line); ++i; break;
                case '{': tokens.emplace_back(TokenType::LBRACE, "{", line); ++i; break;
                case '}': tokens.emplace_back(TokenType::RBRACE, "}", line); ++i; break;
                default:
                    tokens.emplace_back(TokenType::INVALID, std::string(1, c), line);
                    ++i;
            }
        }
    }

    tokens.emplace_back(TokenType::END_OF_FILE, "", line);
    return tokens;
}
