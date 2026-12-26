#include "Memory.h"

Memory::Memory(uint32_t words) {
    memory = std::vector<uint32_t>(words);
}

uint32_t Memory::read(uint32_t addr) const {
    return memory[addr];
}

void Memory::write(uint32_t addr, uint32_t value) {
    memory[addr] = value;
}
