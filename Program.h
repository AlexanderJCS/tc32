#ifndef TC32_PROGRAM_H
#define TC32_PROGRAM_H

#include <cstdint>
#include <string>
#include <vector>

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

struct Statement {
    std::string label;
    Opcode opcode;
    std::string operand;
};

std::vector<uint32_t> assemble(const std::vector<Statement>& statements);


#endif //TC32_PROGRAM_H
