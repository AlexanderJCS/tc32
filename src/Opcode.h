#ifndef OPCODE_H
#define OPCODE_H

enum class Opcode : uint8_t {
    HALT,
    LOAD,
    STORE,
    ADD,
    SUB,
    INPUT,
    OUTPUT,
    JUMP,
    SKIPZERO,
    SKIPPOS,
    SKIPNEG,
    SKIPERR,
    LOADI,
    STOREI,
    SHIFT,
    AND,
    XOR,
    DATA
};

#endif //OPCODE_H
