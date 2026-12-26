#include "computer/Computer.h"
#include "assembler/Program.h"


int main() {
    auto program = assemble({
            Statement{"",        Opcode::LOAD,     "counter"},
            Statement{"loop",    Opcode::OUTPUT,   ""},
            Statement{"",        Opcode::SUB,      "one"},
            Statement{"",        Opcode::STORE,    "counter"},
            Statement{"",        Opcode::SKIPZERO, ""},
            Statement{"",        Opcode::JUMP,     "loop"},
            Statement{"",        Opcode::HALT,     ""},
            Statement{"counter", Opcode::DATA,     "5"},
            Statement{"one",     Opcode::DATA,     "1"}
    });

    Computer computer{program};
    computer.run();

    return 0;
}
