#include "CPU.h"

#include "../consts.h"

void CPU::incrPC(int n) {
    pc = (pc + n) % MEMORY_SIZE;  // mod 2^24 (32 - 8 bit instruction size)
}

void CPU::setAcc(uint32_t acc) {
    this->acc = acc;
}

void CPU::setPC(uint32_t pc) {
    this->pc = pc;
}

void CPU::setRF(bool rf) {
    this->rf = rf;
}

void CPU::setAEB(bool aeb) {
    this->aeb = aeb;
}

void CPU::setHP(uint32_t hp) {
    this->hp = hp;
}

void CPU::setSP(uint32_t sp) {
    this->sp = sp;
}

uint32_t CPU::getAcc() const {
    return acc;
}

uint32_t CPU::getPC() const {
    return pc;
}

bool CPU::getRF() const {
    return rf;
}

bool CPU::getAEB() const {
    return aeb;
}

uint32_t CPU::getSP() const {
    return sp;
}

uint32_t CPU::getHP() const {
    return hp;
}
