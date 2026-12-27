#ifndef TOKEN_H
#define TOKEN_H

enum class TokenType {
    IDENTIFIER,
    LITERAL,

    // Keywords
    INT,
    FLOAT,
    IF,
    WHILE,
    FUN,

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

#endif //TOKEN_H
