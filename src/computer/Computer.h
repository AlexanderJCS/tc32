#ifndef TC32_COMPUTER_H
#define TC32_COMPUTER_H

#include "CPU.h"
#include "Memory.h"
#include "../consts.h"


class Computer {
public:
    Computer(const std::vector<uint32_t>& instructions);

    void doLoad(uint32_t addr);
    void doStore(uint32_t addr);

    void doAdd(uint32_t addr);
    void doSub(uint32_t addr);

    void doInput();
    void doOutput();

    void doJump(uint32_t addr);
    void doSkipZero();
    void doSkipPos();
    void doSkipErr();

    void doLoadi(uint32_t addr);
    void doStorei(uint32_t addr);
    void doShift(uint32_t addr);

    void doAnd(uint32_t addr);
    void doXor(uint32_t addr);

    void doLit(uint32_t val);
    void doPush(uint32_t val);
    void doPop();

    void doMul(uint32_t addr);
    void doDiv(uint32_t addr);
    void doMod(uint32_t addr);
    void doFAdd(uint32_t addr);
    void doFSub(uint32_t addr);
    void doFMul(uint32_t addr);
    void doFDiv(uint32_t addr);

    void doHalt();

    void nextConfig();
    void run();

private:
    CPU cpu;
    Memory memory;
};


#endif //TC32_COMPUTER_H
