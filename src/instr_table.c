#include <string.h>

#include "instr_table.h"

/* RV32I subset required by the lab.
 * Metadata based on the standard RISC-V reference card.
 */
static const instr_desc_t g_instrs[] = {
    /* name,  format, opcode, funct3, funct7 */
    { "add",   FMT_R,  0x33,   0x0,   0x00 },
    { "sub",   FMT_R,  0x33,   0x0,   0x20 },
    { "and",   FMT_R,  0x33,   0x7,   0x00 },
    { "or",    FMT_R,  0x33,   0x6,   0x00 },
    { "xor",   FMT_R,  0x33,   0x4,   0x00 },
    { "sll",   FMT_R,  0x33,   0x1,   0x00 },
    { "srl",   FMT_R,  0x33,   0x5,   0x00 },
    { "sra",   FMT_R,  0x33,   0x5,   0x20 },
    { "slt",   FMT_R,  0x33,   0x2,   0x00 },
    { "sltu",  FMT_R,  0x33,   0x3,   0x00 },

    { "addi",  FMT_I,  0x13,   0x0,   0x00 },
    { "andi",  FMT_I,  0x13,   0x7,   0x00 },
    { "ori",   FMT_I,  0x13,   0x6,   0x00 },
    { "xori",  FMT_I,  0x13,   0x4,   0x00 },
    { "slti",  FMT_I,  0x13,   0x2,   0x00 },
    { "sltiu", FMT_I,  0x13,   0x3,   0x00 },

    /* shift-immediate variants use same opcode but funct7 distinguishes */
    { "slli",  FMT_I,  0x13,   0x1,   0x00 },
    { "srli",  FMT_I,  0x13,   0x5,   0x00 },
    { "srai",  FMT_I,  0x13,   0x5,   0x20 },

    /* Loads (I) and stores (S) */
    { "lb",    FMT_I,  0x03,   0x0,   0x00 },
    { "lh",    FMT_I,  0x03,   0x1,   0x00 },
    { "lw",    FMT_I,  0x03,   0x2,   0x00 },
    { "lbu",   FMT_I,  0x03,   0x4,   0x00 },
    { "lhu",   FMT_I,  0x03,   0x5,   0x00 },

    { "sb",    FMT_S,  0x23,   0x0,   0x00 },
    { "sh",    FMT_S,  0x23,   0x1,   0x00 },
    { "sw",    FMT_S,  0x23,   0x2,   0x00 },

    /* Branches */
    { "beq",   FMT_B,  0x63,   0x0,   0x00 },
    { "bne",   FMT_B,  0x63,   0x1,   0x00 },
    { "blt",   FMT_B,  0x63,   0x4,   0x00 },
    { "bge",   FMT_B,  0x63,   0x5,   0x00 },
    { "bltu",  FMT_B,  0x63,   0x6,   0x00 },
    { "bgeu",  FMT_B,  0x63,   0x7,   0x00 },

    /* Jumps */
    { "jal",   FMT_J,  0x6F,   0x0,   0x00 },
    { "jalr",  FMT_I,  0x67,   0x0,   0x00 },
};

const instr_desc_t *find_instruction(const char *mnemonic) {
    if (!mnemonic) {
        return NULL;
    }
    for (size_t i = 0; i < sizeof(g_instrs) / sizeof(g_instrs[0]); i++) {
        if (strcmp(g_instrs[i].name, mnemonic) == 0) {
            return &g_instrs[i];
        }
    }
    return NULL;
}

