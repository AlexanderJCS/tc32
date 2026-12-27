#include "Lexer.h"

#include <stdexcept>


char next(std::string_view& s) {
    if (s.empty()) {
        throw std::out_of_range("String empty");
    }

    char ch = s.front();
    s.remove_prefix(1);

    return ch;
}

char peek(std::string_view s) {
    if (s.empty()) {
        throw std::out_of_range("String empty");
    }

    return s.front();
}

bool isIdentifierStart(char ch) {
    // Is an identifier start if the char is a-z, A-Z, or _
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch == '_');
}

bool isIdentifierPart(char ch) {
    return isIdentifierStart(ch) || (ch >= '0' && ch <= '9');
}

void skipWhitespace(std::string_view& input) {
    while (!input.empty()) {
        char ch = peek(input);

        if (ch == '\n' ||
            !std::isspace(static_cast<unsigned char>(ch))) {
            break;
        }

        next(input);
    }
}

Token scanIdentifier(std::string_view& input) {
    std::string identifier;

    while (!input.empty() && isIdentifierPart(peek(input))) {
        identifier += next(input);
    }

    auto it = KEYWORDS.find(identifier);

    if (it != KEYWORDS.end()) {
        return Token{it->second, identifier};
    }

    return Token{TokenType::IDENTIFIER, identifier};
}

Token scanNumber(std::string_view& input) {
    std::string number;
    bool hasDecimal = false;

    while (!input.empty()) {
        char ch = peek(input);

        if (ch == '.') {
            if (hasDecimal) {
                throw std::runtime_error("Multiple decimal points in number");
            }

            hasDecimal = true;
        } else if (ch < '0' || ch > '9') {
            break;
        }

        number += next(input);
    }

    return Token{TokenType::LITERAL, number};
}

Token scanSymbol(std::string_view& input) {
    char first = next(input);
    std::string symbol(1, first);

    // Attempt to match a two-character symbol
    if (!input.empty()) {
        std::string combined = symbol + peek(input);

        auto it = IMMEDIATE_TOKENS.find(combined);

        if (it != IMMEDIATE_TOKENS.end()) {
            next(input);
            return Token(it->second, combined);
        }
    }

    // Fall back to a single-character symbol
    auto it = IMMEDIATE_TOKENS.find(symbol);

    if (it != IMMEDIATE_TOKENS.end()) {
        return Token(it->second, symbol);
    }

    throw std::runtime_error("Unexpected symbol: " + symbol);
}

std::vector<Token> tokenize(std::string_view input) {
    std::vector<Token> tokens;

    while (!input.empty()) {
        char ch = peek(input);

        if (ch == '\n') {
            tokens.push_back(scanSymbol(input));
        } else if (std::isspace(static_cast<unsigned char>(ch))) {
            skipWhitespace(input);
        } else if (isIdentifierStart(ch)) {
            tokens.push_back(scanIdentifier(input));
        } else if (std::isdigit(static_cast<unsigned char>(ch))) {
            tokens.push_back(scanNumber(input));
        } else {
            tokens.push_back(scanSymbol(input));
        }
    }

    return tokens;
}

