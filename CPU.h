#ifndef TC32_CPU_H
#define TC32_CPU_H


#include "Memory.h"

class CPU {
public:
    void incrPC(int n);

    void setAcc(uint32_t acc);
    void setPC(uint32_t pc);
    void setRF(bool rf);
    void setAEB(bool aeb);

    uint32_t getAcc() const;
    uint32_t getPC() const;
    bool getRF() const;
    bool getAEB() const;

private:
    uint32_t acc = 0;
    uint32_t pc = 0;
    bool rf = true;
    bool aeb = false;
};


#endif //TC32_CPU_H
