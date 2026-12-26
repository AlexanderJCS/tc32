#ifndef TC32_CONSTS_H
#define TC32_CONSTS_H

#include <cstdint>

constexpr uint32_t ADDRESS_BITS = 24;
constexpr uint32_t ADDRESS_MASK = 0x00FFFFFFu;
constexpr uint32_t OPCODE_MASK  = 0xFF000000u;
constexpr uint32_t MEMORY_SIZE = 1u << ADDRESS_BITS;

#endif  // TC32_CONSTS_H
