#ifndef DEVICES_H
#define DEVICES_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t reg[32];
    uint32_t pc;
    uint8_t *memory;
    uint32_t mem_size;
    uint32_t mem_offset;
    uint8_t *mmio;
    uint32_t mmio_size;
    uint32_t mmio_offset;
    bool halt;
    bool breakpoint;
} Core32I;

void update_Core32I(Core32I *hart);

#endif