#include "devices.h"
#include "myString.h"

#include <stdio.h>
#include <stdlib.h>

void breakPoint_Core32I(Core32I *hart) {
    char **tokens = NULL;
    int tokenLength = 0;
    char command[32];

    while(true) {
        printf("> ");
        fgets(command, 32, stdin);
        my_strcspn(command);
        tokenLength = my_strtok(&tokens, command, ' ');
        if (my_strcmp(tokens[0], "regDump")) {
            printf("PC: %08x\n", hart->pc);
            for (int i = 0; i < 31; i++) {
                printf("x%d: %08x\n", i+1, hart->reg[i+1]);
            }
        } else if (my_strcmp(tokens[0], "memDump")) {
            int start, end;
            sscanf(tokens[1], "%x", &start);
            sscanf(tokens[2], "%x", &end);
            //alignment with 16
            start -= start % 16;
            end += 16 - ((end % 16) + 1);
            printf("          00 01 02 03 04 05 06 07  08 09 0a 0b 0c 0d 0e 0f\n");
            for (int i = start; i <= end; i++) {
                if (i == start) {
                    printf("%08x: %02x ", i, hart->memory[i - hart->mem_offset]);
                } else if (i % 16 == 0) {
                    printf("\n%08x: %02x ", i, hart->memory[i - hart->mem_offset]);
                } else if (i % 8 == 0) {
                    printf(" %02x ", hart->memory[i - hart->mem_offset]);
                } else {
                    printf("%02x ", hart->memory[i - hart->mem_offset]);
                }
            }
            printf("\n");
        } else if (my_strcmp(tokens[0], "continue")) {
            hart->breakpoint = false;
            break;
        } else if (my_strcmp(tokens[0], "exit")) {
            hart->halt = true;
            hart->breakpoint = false;
            break;
        } else if (my_strcmp(tokens[0], "step")) {
            break;
        } else {
            printf("Error! Invalid Command\n");
        }
    }

    destroyTokens(&tokens, tokenLength);
    return;
}

void update_Core32I(Core32I *hart) {
    if ((hart->pc - hart->mem_offset) >= hart->mem_size) {
        return;
    }
    if (hart->halt) {
        return;
    }
    
    uint32_t instruction;
    datamap4(&hart->memory[hart->pc - hart->mem_offset], &instruction);
    uint32_t opcode = instruction & 0x7f;

    uint32_t funct3, rd, rs1, rs2, funct7, imm12, shtyp, shamt, imm20, data;

    if (instruction == 0x00100073) {
        printf("breakpoint\n");
        hart->breakpoint = true;
    }

    if (hart->breakpoint) {
        breakPoint_Core32I(hart);
    }

    switch (opcode) {
        case 0x33:
            rd = (instruction >> 7) & 0x1f;
            funct3 = (instruction >> 12) & 0x7;
            rs1 = (instruction >> 15) & 0x1f;
            rs2 = (instruction >> 20) & 0x1f;
            funct7 = (instruction >> 25) & 0x7f;
            switch (funct3) {
                case 0:
                    if (funct7 == 0x0) {
                        hart->reg[rd] = hart->reg[rs1] + hart->reg[rs2];
                    } else if (funct7 == 0x20) {
                        hart->reg[rd] = hart->reg[rs1] - hart->reg[rs2];
                    }
                break;
                case 1:
                    hart->reg[rd] = hart->reg[rs1] << hart->reg[rs2];
                break;
                case 2:
                    hart->reg[rd] = ((int32_t)hart->reg[rs1] < (int32_t)hart->reg[rs2]) ? 1 : 0;
                break;
                case 3:
                    hart->reg[rd] = (hart->reg[rs1] < hart->reg[rs2]) ? 1 : 0;
                break;
                case 4:
                    hart->reg[rd] = hart->reg[rs1] ^ hart->reg[rs2];
                break;
                case 5:
                    if (funct7 == 0x0) {
                        hart->reg[rd] = hart->reg[rs1] >> hart->reg[rs2];
                    } else if (funct7 == 0x20) {
                        hart->reg[rd] = (int32_t)hart->reg[rs1] >> hart->reg[rs2];
                    }
                break;
                case 6:
                    hart->reg[rd] = hart->reg[rs1] | hart->reg[rs2];
                break;
                case 7:
                    hart->reg[rd] = hart->reg[rs1] & hart->reg[rs2];
                break;
            }
        break;
        case 0x13:
            rd = (instruction >> 7) & 0x1f;
            funct3 = (instruction >> 12) & 0x7;
            rs1 = (instruction >> 15) & 0x1f;
            imm12 = (instruction >> 20) & 0xfff;
            if (imm12 & 0x800) {
                imm12 += 0xfffff000;
            }
            switch (funct3) {
                case 0:
                    hart->reg[rd] = hart->reg[rs1] + imm12;
                break;
                case 1:
                    hart->reg[rd] = hart->reg[rs1] << imm12;
                break;
                case 2:
                    hart->reg[rd] = ((int32_t)hart->reg[rs1] < (int32_t)imm12) ? 1 : 0;
                break;
                case 3:
                    hart->reg[rd] = (hart->reg[rs1] < imm12) ? 1 : 0;
                break;
                case 4:
                    hart->reg[rd] = hart->reg[rs1] ^ imm12;
                break;
                case 5:
                    shamt = imm12 & 0x1f;
                    shtyp = (imm12 >> 5) & 0x3f;
                    if (shtyp == 0x0) {
                        hart->reg[rd] = hart->reg[rs1] >> shamt;
                    } else if (shtyp == 0x20) {
                        hart->reg[rd] = (int32_t)hart->reg[rs1] >> shamt;
                    }
                break;
                case 6:
                    hart->reg[rd] = hart->reg[rs1] | imm12;
                break;
                case 7:
                    hart->reg[rd] = hart->reg[rs1] & imm12;
                break;
            }
        break;
        case 0x37:
            rd = (instruction >> 7) & 0x1f;
            imm20 = (instruction >> 12) & 0xFFFFF;
            if (imm20 & 0x80000) {
                imm20 += 0xfff00000;
            }
            hart->reg[rd] = (imm20 << 12);
        break;
        case 0x17:
            rd = (instruction >> 7) & 0x1f;
            imm20 = (instruction >> 12) & 0xFFFFF;
            if (imm20 & 0x80000) {
                imm20 += 0xfff00000;
            }
            hart->reg[rd] = (imm20 << 12) + hart->pc;
        break;
        case 0x3:
            rd = (instruction >> 7) & 0x1f;
            funct3 = (instruction >> 12) & 0x7;
            rs1 = (instruction >> 15) & 0x1f;
            imm12 = (instruction >> 20) & 0xfff;
            if (imm12 & 0x800) {
                imm12 += 0xfffff000;
            }
            switch (funct3) {
                case 0:
                    data = hart->memory[imm12 + hart->reg[rs1] - hart->mem_offset];
                    if (data & 0x80) {
                        data += 0xffffff00;
                    }
                    hart->reg[rd] = data;
                break;
                case 1:
                    datamap2(&hart->memory[imm12 + hart->reg[rs1] - hart->mem_offset], (uint16_t*)&data);
                    if (data & 0x8000) {
                        data += 0xffff0000;
                    }
                    hart->reg[rd] = data;
                break;
                case 2:
                    datamap4(&hart->memory[imm12 + hart->reg[rs1] - hart->mem_offset], &data);
                    hart->reg[rd] = data;
                break;
                case 4:
                    data = hart->memory[imm12 + hart->reg[rs1]];
                    hart->reg[rd] = data;
                break;
                case 5:
                    datamap2(&hart->memory[imm12 + hart->reg[rs1] - hart->mem_offset], (uint16_t*)&data);
                    hart->reg[rd] = data;
                break;
            }
        break;
        case 0x23:
            funct3 = (instruction >> 12) & 0x7;
            rs1 = (instruction >> 15) & 0x1f;
            rs2 = (instruction >> 20) & 0x1f;
            imm12 = ((instruction >> 7) & 0x1f) + (((instruction >> 21) & 0x7f) << 5);
            if (imm12 & 0x800) {
                imm12 += 0xfffff000;
            }
            switch (funct3) {
                case 0:
                    hart->memory[hart->reg[rs1]+imm12 - hart->mem_offset] = (uint8_t)hart->reg[rs2];
                break;
                case 1:
                    memmap2(hart->memory[hart->reg[rs1]+imm12 - hart->mem_offset], (uint16_t)hart->reg[rs2]);
                break;
                case 2:
                    memmap4(hart->memory[hart->reg[rs1]+imm12 - hart->mem_offset], hart->reg[rs2]);
                break;
            }
        break;
        case 0x6f:
            rd = (instruction >> 7) & 0x1f;
            imm20 = (((instruction >> 21) & 0x3ff) << 1) + (((instruction >> 20) & 1) << 11) + (((instruction >> 12) & 0xff) << 12) + (((instruction >> 31) & 1) << 20);
            if (imm20 & 0x80000) {
                imm20 += 0xfff00000;
            }
            hart->reg[rd] = hart->pc += 4;
            hart->pc += imm20 - 4;
        break;
    }

    hart->pc += 4;
    hart->reg[0] = 0;
}