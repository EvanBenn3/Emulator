#include "myString.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

int my_strtok(char ***tokens, char *string, char del) {
    int ptr = 0;
    int strptr = 0;
    int tokptr = 0;
    (*tokens) = realloc((*tokens), sizeof(char*));
    (*tokens)[tokptr] = NULL;
    while (string[ptr] != 0) {
        if (string[ptr] == del) {
            (*tokens)[tokptr] = realloc((*tokens)[tokptr], (strptr+1)*sizeof(char));
            (*tokens)[tokptr][strptr] = 0;
            tokptr++;
            (*tokens) = realloc((*tokens), (tokptr+1)*sizeof(char*));
            (*tokens)[tokptr] = NULL;
            strptr = 0;
        } else {
            (*tokens)[tokptr] = realloc((*tokens)[tokptr], (strptr+1)*sizeof(char));
            (*tokens)[tokptr][strptr] = string[ptr];
            strptr++;
        }
        ptr++;
    }
    (*tokens)[tokptr] = realloc((*tokens)[tokptr], (strptr+1)*sizeof(char));
    (*tokens)[tokptr][strptr] = 0;
    return ++tokptr;
}

bool my_strcmp(char *string1, char *string2) {
    int ptr = 0;
    while (string1[ptr] != 0 || string2[ptr] != 0) {
        if (string1[ptr] != string2[ptr]) {
            return false;
        }
        ptr++;
    }
    return true;
}

void my_strcspn(char *string) {
    int i = 0;
    while (string[i] != 0) {
        if (string[i] == '\n') {
            string[i] = '\0';
            break;
        }
        i++;
    }
}

void destroyTokens(char ***tokens, int tokenSize) {
    for (int i = 0; i < tokenSize; i++) {
        free((*tokens)[i]);
    }
    free((*tokens));
}

void memmap4(uint8_t *memory, uint32_t data) {
    memory[0] = data & 0xff;
    memory[1] = (data >> 8) & 0xff;
    memory[2] = (data >> 16) & 0xff;
    memory[3] = (data >> 24) & 0xff;
}

void datamap4(uint8_t *memory, uint32_t *data) {
    *data = memory[0] + (memory[1] << 8) + (memory[2] << 16) + (memory[3] << 24);
}

void memmap2(uint8_t *memory, uint16_t data) {
    memory[0] = data & 0xff;
    memory[1] = (data >> 8) & 0xff;
}

void datamap2(uint8_t *memory, uint16_t *data) {
    *data = memory[0] + (memory[1] << 8);
}
