#include "Program.h"

#include <unordered_map>
#include "../consts.h"

std::vector<uint32_t> assemble(const std::vector<Statement>& statements) {
    // Build label map
    std::unordered_map<std::string, uint32_t> labelMap{};

    for (size_t i = 0; i < statements.size(); i++) {
        const Statement& statement = statements[i];
        if (statement.label != "") {
            labelMap[statement.label] = i;
        }
    }

    // Assemble
    std::vector<uint32_t> assembled(statements.size());

    for (size_t i = 0; i < statements.size(); i++) {
        const Statement& statement = statements[i];

        uint32_t opcode = static_cast<uint32_t>(statement.opcode);
        uint32_t addr = 0;

        if (!statement.operand.empty()) {
            addr = labelMap.contains(statement.operand) ?
                    labelMap.at(statement.operand) :
                    std::stoi(statement.operand);
        }

        if (statement.opcode == Opcode::DATA) {
            assembled[i] = static_cast<uint32_t>(std::stoi(statement.operand));
            continue;
        }

        addr = addr & ADDRESS_MASK;
        uint32_t instruction = (opcode << ADDRESS_BITS) + addr;

        assembled[i] = instruction;
    }

    return assembled;
}
