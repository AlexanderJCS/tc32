#ifndef TOKEN_H
#define TOKEN_H

#include <unordered_map>

enum class TokenType {
    IDENTIFIER,
    LITERAL,

    // Keywords
    INT,
    FLOAT,
    IF,
    WHILE,
    FUN,
    RETURN,
    CONTINUE,
    BREAK,

    // Operators
    PLUS,
    MINUS,
    EQUALS,
    DOUBLE_EQUALS,
    STAR,
    SLASH,
    PERCENT,

    // Punctuation
    LPAREN, RPAREN,
    LBRACE, RBRACE,

    NEWLINE,
    END_OF_FILE
};

const std::unordered_map<std::string, TokenType> IMMEDIATE_TOKENS {
        {"=", TokenType::EQUALS},
        {"+", TokenType::PLUS},
        {"-", TokenType::MINUS},
        {"*", TokenType::STAR},
        {"/", TokenType::SLASH},
        {"%", TokenType::PERCENT},
        {"(", TokenType::LPAREN},
        {")", TokenType::RPAREN},
        {"{", TokenType::LBRACE},
        {"}", TokenType::RBRACE},
        {"==", TokenType::DOUBLE_EQUALS},
        {"\n", TokenType::NEWLINE}
};

const std::unordered_map<std::string, TokenType> KEYWORDS {
        {"int", TokenType::INT},
        {"float", TokenType::FLOAT},
        {"if", TokenType::IF},
        {"while", TokenType::WHILE},
        {"fun", TokenType::FUN},
        {"return", TokenType::RETURN},
        {"continue", TokenType::CONTINUE},
        {"break", TokenType::BREAK}
};

struct Token {
    TokenType type;
    std::string val;
};

#endif //TOKEN_H
