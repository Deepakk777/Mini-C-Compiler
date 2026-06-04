#include <iostream>
#include <fstream>
#include <memory>

#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "interpreter.h"
#include "ast.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: mini_c_compiler <source-file>" << std::endl;
        return 1;
    }

    // Read source file
    std::ifstream inputFile(argv[1]);
    if (!inputFile) {
        std::cerr << "Error: Cannot open file " << argv[1] << std::endl;
        return 1;
    }

    std::string sourceCode((std::istreambuf_iterator<char>(inputFile)),
                            std::istreambuf_iterator<char>());

    try {
        // --- Lexing ---
        auto tokens = tokenize(sourceCode);

        // --- Parsing ---
        Parser parser(tokens);
        ASTNodePtr ast = parser.parseProgram();

        // --- Semantic Analysis ---
        SemanticAnalyzer semanticAnalyzer;
        semanticAnalyzer.analyze(ast);

        // --- Interpretation ---
        Interpreter interpreter;
        interpreter.interpret(ast);

    } catch (const std::exception& e) {
        std::cerr << "Error during compilation or execution: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
