#ifndef TC32_CPU_H
#define TC32_CPU_H

#include "Memory.h"
#include "../consts.h"

class CPU {
public:
    void incrPC(int n);

    void setAcc(uint32_t acc);
    void setPC(uint32_t pc);
    void setRF(bool rf);
    void setAEB(bool aeb);
    void setHP(uint32_t hp);
    void setSP(uint32_t sp);

    uint32_t getAcc() const;
    uint32_t getPC() const;
    uint32_t getHP() const;
    uint32_t getSP() const;
    bool getRF() const;
    bool getAEB() const;

private:
    uint32_t acc = 0;  // accumulator
    uint32_t pc = 0;  // program counter
    uint32_t hp = 0;  // heap pointer
    uint32_t sp = MEMORY_SIZE - 1;  // stack pointer
    bool rf = true;  // run flag
    bool aeb = false;  // arithemetic error bit
};


#endif //TC32_CPU_H
