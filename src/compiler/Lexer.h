#ifndef LEXER_H
#define LEXER_H

#include <vector>
#include <string>

#include "Token.h"

std::vector<TokenType> tokenize(std::string input);

#endif //LEXER_H
