#include "Computer.h"

#include <bit>
#include <iostream>

Computer::Computer(const std::vector<uint32_t>& instructions) : memory(Memory{MEMORY_SIZE}){
    for (size_t i = 0; i < instructions.size(); i++) {
        memory.write(i, instructions[i]);
    }

    cpu = CPU{};
}


void Computer::doLoad(uint32_t addr) {
    cpu.setAcc(memory.read(addr));
    cpu.incrPC(1);
}

void Computer::doStore(uint32_t addr) {
    memory.write(addr, cpu.getAcc());
    cpu.incrPC(1);
}

void Computer::doAdd(uint32_t addr) {
    uint32_t a = cpu.getAcc();
    uint32_t b = memory.read(addr);

    uint32_t result = a + b;
    bool overflow = (~(a ^ b) & (a ^ result)) >> 31;

    cpu.setAEB(overflow);
    cpu.setAcc(result);
    cpu.incrPC(1);
}

void Computer::doSub(uint32_t addr) {
    uint32_t a = cpu.getAcc();
    uint32_t b = memory.read(addr);

    uint32_t result = a - b;
    bool overflow = ((a ^ b) & (a ^ result)) >> 31;

    cpu.setAEB(overflow);
    cpu.setAcc(result);
    cpu.incrPC(1);
}

void Computer::doInput() {
    std::cout << "> ";
    uint32_t in;
    std::cin >> in;

    cpu.setAcc(in);
    cpu.incrPC(1);
}

void Computer::doOutput() {
    std::cout << cpu.getAcc() << std::endl;
    cpu.incrPC(1);
}

void Computer::doJump(uint32_t addr) {
    cpu.setPC(addr);
}

void Computer::doSkipZero() {
    if (cpu.getAcc() == 0) {
        cpu.incrPC(2);
    } else {
        cpu.incrPC(1);
    }
}

void Computer::doSkipPos() {
    int32_t acc = std::bit_cast<int32_t>(cpu.getAcc());
    cpu.incrPC(acc > 0 ? 2 : 1);
}

void Computer::doSkipErr() {
    if (cpu.getAEB()) {
        cpu.incrPC(2);
    } else {
        cpu.incrPC(1);
    }

    cpu.setAEB(false);
}

void Computer::doShift(uint32_t addr) {
    int32_t shiftAmount = std::bit_cast<int32_t>(memory.read(addr));

    if (shiftAmount > 0) {
        cpu.setAcc(cpu.getAcc() >> shiftAmount);
    } else {
        cpu.setAcc(cpu.getAcc() << -shiftAmount);
    }

    cpu.incrPC(1);
}

void Computer::doLoadi(uint32_t addr) {
    uint32_t indirect = memory.read(addr) & ADDRESS_MASK;
    doLoad(indirect);
}

void Computer::doStorei(uint32_t addr) {
    uint32_t indirect = memory.read(addr) & ADDRESS_MASK;
    doStore(indirect);
}

void Computer::doAnd(uint32_t addr) {
    cpu.setAcc(cpu.getAcc() & memory.read(addr));
    cpu.incrPC(1);
}


void Computer::doXor(uint32_t addr) {
    cpu.setAcc(cpu.getAcc() ^ memory.read(addr));
    cpu.incrPC(1);
}

void Computer::doHalt() {
    cpu.setRF(false);
}

void Computer::nextConfig() {
    uint32_t atPC = memory.read(cpu.getPC());
    uint32_t opcode = (atPC & OPCODE_MASK) >> ADDRESS_BITS;
    uint32_t addr = atPC & ADDRESS_MASK;

    switch (opcode) {
        case 0:
            doHalt();
            break;
        case 1:
            doLoad(addr);
            break;
        case 2:
            doStore(addr);
            break;
        case 3:
            doAdd(addr);
            break;
        case 4:
            doSub(addr);
            break;
        case 5:
            doInput();
            break;
        case 6:
            doOutput();
            break;
        case 7:
            doJump(addr);
            break;
        case 8:
            doSkipZero();
            break;
        case 9:
            doSkipPos();
            break;
        case 10:
            doSkipErr();
            break;
        case 11:
            doLoadi(addr);
            break;
        case 12:
            doStorei(addr);
            break;
        case 13:
            doShift(addr);
            break;
        case 14:
            doAnd(addr);
            break;
        case 15:
            doXor(addr);
            break;
    }
}

void Computer::run() {
    while (cpu.getRF()) {
        nextConfig();
    }
}
