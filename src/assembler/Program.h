#ifndef TC32_PROGRAM_H
#define TC32_PROGRAM_H

#include <string>
#include <vector>

#include "../Opcode.h"

struct Statement {
    std::string label;
    Opcode opcode;
    std::string operand;
};

std::vector<uint32_t> assemble(const std::vector<Statement>& statements);


#endif //TC32_PROGRAM_H
