#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J
} instr_format_t;

typedef struct {
    const char    *name;
    instr_format_t format;
    uint8_t        opcode;
    uint8_t        funct3;
    uint8_t        funct7;
} instr_desc_t;

const instr_desc_t *find_instruction(const char *mnemonic);

#endif /* INSTR_TABLE_H */

