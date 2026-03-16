#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "instr_table.h"
#include "registers.h"
#include "symbols.h"
#include "encode.h"

/* Simple two-pass assembler over an array of lines.
 * Pass 1: record labels (address = line_index * 4).
 * Pass 2: encode supported instructions (currently R and I formats).
 */

int assemble_lines(const char **lines, size_t num_lines, uint32_t *out_words) {
    symbols_reset();

    /* Pass 1: collect labels */
    for (size_t i = 0; i < num_lines; i++) {
        parsed_line_t pl;
        if (parse_line(lines[i], &pl) != 0) {
            continue; /* skip empty/comment/invalid */
        }
        if (pl.label[0] != '\0') {
            if (symbols_add(pl.label, (int32_t)(i * 4)) != 0) {
                fprintf(stderr, "Duplicate label: %s\n", pl.label);
                return -1;
            }
        }
    }

    /* Pass 2: encode instructions */
    for (size_t i = 0; i < num_lines; i++) {
        parsed_line_t pl;
        if (parse_line(lines[i], &pl) != 0) {
            continue;
        }

        const instr_desc_t *desc = find_instruction(pl.mnemonic);
        if (!desc) {
            fprintf(stderr, "Unknown mnemonic: %s\n", pl.mnemonic);
            return -1;
        }

        uint32_t word = 0;

        switch (desc->format) {
        case FMT_R: {
            if (pl.num_operands != 3) {
                return -1;
            }
            int rd  = parse_register(pl.operands[0]);
            int rs1 = parse_register(pl.operands[1]);
            int rs2 = parse_register(pl.operands[2]);
            if (rd < 0 || rs1 < 0 || rs2 < 0) {
                return -1;
            }
            word = encode_r(desc->funct7, (uint8_t)rs2, (uint8_t)rs1,
                            desc->funct3, (uint8_t)rd, desc->opcode);
            break;
        }
        case FMT_I: {
            /* I-type covers immediate arithmetic, loads, and jalr.
             * For this lab we expect 3 operands:
             *   - arithmetic:  rd, rs1, imm
             *   - loads:       rd, imm(rs1)  (we parse imm and base separately)
             *   - jalr:        rd, rs1, imm
             */
            if (strcmp(desc->name, "lb") == 0 ||
                strcmp(desc->name, "lbu") == 0 ||
                strcmp(desc->name, "lh") == 0 ||
                strcmp(desc->name, "lhu") == 0 ||
                strcmp(desc->name, "lw") == 0) {
                if (pl.num_operands != 2) {
                    return -1;
                }
                int rd = parse_register(pl.operands[0]);
                /* operand[1] form: imm(rs1) */
                char *paren = strchr(pl.operands[1], '(');
                if (!paren) return -1;
                *paren = '\0';
                char *base = paren + 1;
                char *end_paren = strchr(base, ')');
                if (!end_paren) return -1;
                *end_paren = '\0';
                int imm = (int)strtol(pl.operands[1], NULL, 0);
                int rs1 = parse_register(base);
                if (rd < 0 || rs1 < 0) return -1;
                word = encode_i(imm, (uint8_t)rs1, desc->funct3,
                                (uint8_t)rd, desc->opcode);
            } else if (strcmp(desc->name, "jalr") == 0) {
                if (pl.num_operands != 3) return -1;
                int rd  = parse_register(pl.operands[0]);
                int rs1 = parse_register(pl.operands[1]);
                int imm = (int)strtol(pl.operands[2], NULL, 0);
                if (rd < 0 || rs1 < 0) return -1;
                word = encode_i(imm, (uint8_t)rs1, desc->funct3,
                                (uint8_t)rd, desc->opcode);
            } else {
                /* arithmetic and slti* / shifts */
                if (pl.num_operands != 3) {
                    return -1;
                }
                int rd  = parse_register(pl.operands[0]);
                int rs1 = parse_register(pl.operands[1]);
                int imm = (int)strtol(pl.operands[2], NULL, 0);
                if (rd < 0 || rs1 < 0) {
                    return -1;
                }
                /* shift immediates use shamt in imm and may need funct7 bits:
                 * we rely on instr_table's funct7 and encode_i's masking.
                 */
                word = encode_i(imm, (uint8_t)rs1, desc->funct3,
                                (uint8_t)rd, desc->opcode);
            }
            break;
        }
        case FMT_S: {
            if (pl.num_operands != 2) {
                return -1;
            }
            int rs2 = parse_register(pl.operands[0]);
            /* operand[1] form: imm(rs1) */
            char *paren = strchr(pl.operands[1], '(');
            if (!paren) return -1;
            *paren = '\0';
            char *base = paren + 1;
            char *end_paren = strchr(base, ')');
            if (!end_paren) return -1;
            *end_paren = '\0';
            int imm = (int)strtol(pl.operands[1], NULL, 0);
            int rs1 = parse_register(base);
            if (rs1 < 0 || rs2 < 0) return -1;
            word = encode_s(imm, (uint8_t)rs2, (uint8_t)rs1,
                            desc->funct3, desc->opcode);
            break;
        }
        case FMT_B: {
            if (pl.num_operands != 3) {
                return -1;
            }
            int rs1 = parse_register(pl.operands[0]);
            int rs2 = parse_register(pl.operands[1]);
            if (rs1 < 0 || rs2 < 0) return -1;
            int32_t target_addr;
            if (symbols_find(pl.operands[2], &target_addr) != 0) {
                fprintf(stderr, "Unknown label: %s\n", pl.operands[2]);
                return -1;
            }
            int32_t pc = (int32_t)(i * 4);
            int32_t offset = target_addr - pc;
            /* Branch immediates are in multiples of 2 bytes; shift right by 1
             * so encode_b sees imm[12:0].
             */
            int32_t imm13 = offset >> 1;
            word = encode_b(imm13, (uint8_t)rs2, (uint8_t)rs1,
                            desc->funct3, desc->opcode);
            break;
        }
        case FMT_J: {
            if (strcmp(desc->name, "jal") == 0) {
                if (pl.num_operands != 2) {
                    return -1;
                }
                int rd = parse_register(pl.operands[0]);
                if (rd < 0) return -1;
                int32_t target_addr;
                if (symbols_find(pl.operands[1], &target_addr) != 0) {
                    fprintf(stderr, "Unknown label: %s\n", pl.operands[1]);
                    return -1;
                }
                int32_t pc = (int32_t)(i * 4);
                int32_t offset = target_addr - pc;
                int32_t imm21 = offset >> 1;
                word = encode_j(imm21, (uint8_t)rd, desc->opcode);
            } else {
                return -1;
            }
            break;
        }
        default:
            return -1;
        }

        out_words[i] = word;
    }

    return 0;
}

