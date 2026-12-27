#include "Lexer.h"

std::vector<TokenType> tokenize(std::string input) {
    std::vector<TokenType> tokens;
    std::string buffer;

    size_t line = 1;
    size_t pos = 0;

    for (size_t i = 0; i < input.size(); i++) {
        char ch = input[i];

        if (ch == '\n') {
            line++;
            pos = 0;
        }


    }
}

