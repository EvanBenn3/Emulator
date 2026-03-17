#include <stdio.h>
#include <stdlib.h>

#include "devices.h"
#include "myString.h"

#define MEM_OFFSET 0x80000000
#define MEM_SIZE 4096

int main() {
    Core32I core = {{0}, MEM_OFFSET, malloc(MEM_SIZE), MEM_SIZE, MEM_OFFSET, malloc(4096), 4096, 0x1000, false, false};
    
    FILE *machine = fopen("machine.txt", "r");

    char line[9];
    int count = 0;
    uint32_t inst;
    while (fgets(line, sizeof(line), machine)) {
        sscanf(line, "%x", &inst);
        memmap4(&core.memory[core.pc - core.mem_offset] + count, inst);
        count += 4;
    }

    fclose(machine);

    while (!core.halt) {
        update_Core32I(&core);
    }
    
    return 0;
}