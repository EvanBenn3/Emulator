#ifndef MYSTRING_H
#define MYSTRING_H

#include <stdbool.h>
#include <stdint.h>

int my_strtok(char ***tokens, char *string, char del);
bool my_strcmp(char *string1, char *string2);
void my_strcspn(char *string);
void destroyTokens(char ***tokens, int tokenSize);
void memmap4(uint8_t *memory, uint32_t data);
void datamap4(uint8_t *memory, uint32_t *data);
void memmap2(uint8_t *memory, uint16_t data);
void datamap2(uint8_t *memory, uint16_t *data);

#endif