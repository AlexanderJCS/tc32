#ifndef TC32_MEMORY_H
#define TC32_MEMORY_H

#include <cstdint>
#include <vector>


class Memory {
public:
    Memory(uint32_t words);

    uint32_t read(uint32_t addr) const;
    void write(uint32_t addr, uint32_t value);

private:
    std::vector<uint32_t> memory;
};


#endif //TC32_MEMORY_H
