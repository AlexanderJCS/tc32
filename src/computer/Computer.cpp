#include "Computer.h"

#include <bit>
#include <iostream>

#include "../Opcode.h"

Computer::Computer(const std::vector<uint32_t>& instructions) : memory(Memory{MEMORY_SIZE}){
    for (size_t i = 0; i < instructions.size(); i++) {
        memory.write(i, instructions[i]);
    }

    cpu = CPU{};
    cpu.setHP(instructions.size());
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

void Computer::doLit(uint32_t val) {
    cpu.setAcc(val);
    cpu.incrPC(1);
}

void Computer::doPush(uint32_t val) {
    if (cpu.getSP() <= cpu.getHP()) {
        throw std::runtime_error("Stack overflow");
    }

    cpu.setSP(cpu.getSP() - 1);
    memory.write(cpu.getSP(), val);

    cpu.incrPC(1);
}

void Computer::doPop() {
    if (cpu.getSP() == MEMORY_SIZE) {
        throw std::runtime_error("Stack underflow");
    }

    cpu.setAcc(memory.read(cpu.getSP()));
    memory.write(cpu.getSP(), 0);
    cpu.setSP(cpu.getSP() + 1);

    cpu.incrPC(1);
}

void Computer::doMul(uint32_t addr) {
    uint32_t a = cpu.getAcc();
    uint32_t b = memory.read(addr);

    bool negA = a >> 31;
    bool negB = b >> 31;

    uint32_t magA = negA ? 0u - a : a;
    uint32_t magB = negB ? 0u - b : b;

    uint32_t limit = (negA != negB) ? 0x80000000u : 0x7FFFFFFFu;
    bool overflow = magB != 0 && magA > limit / magB;

    cpu.setAEB(overflow);
    cpu.setAcc(a * b);
    cpu.incrPC(1);
}

void Computer::doDiv(uint32_t addr) {
    int32_t a = std::bit_cast<int32_t>(cpu.getAcc());
    int32_t b = std::bit_cast<int32_t>(memory.read(addr));

    if (b == 0 || (a == INT32_MIN && b == -1)) {
        cpu.setAEB(true);
        cpu.setAcc(0);
    } else {
        cpu.setAEB(false);
        cpu.setAcc(std::bit_cast<uint32_t>(a / b));
    }

    cpu.incrPC(1);
}

void Computer::doMod(uint32_t addr) {
    int32_t a = std::bit_cast<int32_t>(cpu.getAcc());
    int32_t b = std::bit_cast<int32_t>(memory.read(addr));

    if (b == 0 || (a == INT32_MIN && b == -1)) {
        cpu.setAEB(true);
        cpu.setAcc(0);
    } else {
        cpu.setAEB(false);
        cpu.setAcc(std::bit_cast<uint32_t>(a % b));
    }

    cpu.incrPC(1);
}

void Computer::doFAdd(uint32_t addr) {
    cpu.setAcc(
        std::bit_cast<uint32_t>(
            std::bit_cast<float>(cpu.getAcc()) +
            std::bit_cast<float>(memory.read(addr))
        ));
    cpu.incrPC(1);
}

void Computer::doFSub(uint32_t addr) {
    cpu.setAcc(
        std::bit_cast<uint32_t>(
            std::bit_cast<float>(cpu.getAcc()) -
            std::bit_cast<float>(memory.read(addr))
        ));
    cpu.incrPC(1);
}

void Computer::doFMul(uint32_t addr) {
    cpu.setAcc(
        std::bit_cast<uint32_t>(
            std::bit_cast<float>(cpu.getAcc()) *
            std::bit_cast<float>(memory.read(addr))
        ));
    cpu.incrPC(1);
}

void Computer::doFDiv(uint32_t addr) {
    cpu.setAcc(
        std::bit_cast<uint32_t>(
            std::bit_cast<float>(cpu.getAcc()) /
            std::bit_cast<float>(memory.read(addr))
        ));
    cpu.incrPC(1);
}

void Computer::doHalt() {
    cpu.setRF(false);
}

void Computer::nextConfig() {
    uint32_t atPC = memory.read(cpu.getPC());
    auto opcode = static_cast<Opcode>((atPC & OPCODE_MASK) >> ADDRESS_BITS);
    uint32_t addr = atPC & ADDRESS_MASK;

    switch (opcode) {
    case Opcode::HALT:
        doHalt();
        break;
    case Opcode::LOAD:
        doLoad(addr);
        break;
    case Opcode::STORE:
        doStore(addr);
        break;
    case Opcode::ADD:
        doAdd(addr);
        break;
    case Opcode::SUB:
        doSub(addr);
        break;
    case Opcode::INPUT:
        doInput();
        break;
    case Opcode::OUTPUT:
        doOutput();
        break;
    case Opcode::JUMP:
        doJump(addr);
        break;
    case Opcode::SKIPZERO:
        doSkipZero();
        break;
    case Opcode::SKIPPOS:
        doSkipPos();
        break;
    case Opcode::SKIPERR:
        doSkipErr();
        break;
    case Opcode::LOADI:
        doLoadi(addr);
        break;
    case Opcode::STOREI:
        doStorei(addr);
        break;
    case Opcode::SHIFT:
        doShift(addr);
        break;
    case Opcode::AND:
        doAnd(addr);
        break;
    case Opcode::XOR:
        doXor(addr);
        break;
    case Opcode::LIT:
        doLit(addr);
        break;
    case Opcode::PUSH:
        doPush(addr);
        break;
    case Opcode::POP:
        doPop();
        break;
    case Opcode::MUL:
        doMul(addr);
        break;
    case Opcode::DIV:
        doDiv(addr);
        break;
    case Opcode::MOD:
        doMod(addr);
        break;
    case Opcode::FADD:
        doFAdd(addr);
        break;
    case Opcode::FSUB:
        doFSub(addr);
        break;
    case Opcode::FMUL:
        doFMul(addr);
        break;
    case Opcode::FDIV:
        doFDiv(addr);
        break;
    }
}

void Computer::run() {
    while (cpu.getRF()) {
        nextConfig();
    }
}
