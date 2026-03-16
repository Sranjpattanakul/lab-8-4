#include "encode.h"

uint32_t encode_r(uint8_t funct7, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t rd, uint8_t opcode) {
    return ((uint32_t)funct7 << 25) |
           ((uint32_t)rs2    << 20) |
           ((uint32_t)rs1    << 15) |
           ((uint32_t)funct3 << 12) |
           ((uint32_t)rd     << 7)  |
           ((uint32_t)opcode);
}

uint32_t encode_i(int32_t imm12, uint8_t rs1,
                  uint8_t funct3, uint8_t rd, uint8_t opcode) {
    uint32_t imm = (uint32_t)(imm12 & 0xFFF);
    return (imm              << 20) |
           ((uint32_t)rs1    << 15) |
           ((uint32_t)funct3 << 12) |
           ((uint32_t)rd     << 7)  |
           ((uint32_t)opcode);
}

uint32_t encode_s(int32_t imm12, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t opcode) {
    uint32_t imm = (uint32_t)(imm12 & 0xFFF);
    uint32_t imm_lo = imm & 0x1F;        /* bits 4:0 */
    uint32_t imm_hi = (imm >> 5) & 0x7F; /* bits 11:5 */
    return (imm_hi           << 25) |
           ((uint32_t)rs2    << 20) |
           ((uint32_t)rs1    << 15) |
           ((uint32_t)funct3 << 12) |
           (imm_lo           << 7)  |
           ((uint32_t)opcode);
}

uint32_t encode_b(int32_t imm13, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t opcode) {
    /* imm13 is bits [12:0] of the branch offset (already shifted right by 1) */
    uint32_t imm = (uint32_t)(imm13 & 0x1FFF);
    uint32_t bit12   = (imm >> 12) & 0x1;
    uint32_t bit11   = (imm >> 11) & 0x1;
    uint32_t bits10_5= (imm >> 5)  & 0x3F;
    uint32_t bits4_1 = (imm >> 1)  & 0xF;

    return (bit12            << 31) |
           (bits10_5         << 25) |
           ((uint32_t)rs2    << 20) |
           ((uint32_t)rs1    << 15) |
           ((uint32_t)funct3 << 12) |
           (bits4_1          << 8)  |
           (bit11            << 7)  |
           ((uint32_t)opcode);
}

uint32_t encode_j(int32_t imm21, uint8_t rd, uint8_t opcode) {
    /* imm21 is bits [20:0] of the jump offset (already shifted right by 1) */
    uint32_t imm = (uint32_t)(imm21 & 0x1FFFFF);
    uint32_t bit20     = (imm >> 20) & 0x1;
    uint32_t bits10_1  = (imm >> 1)  & 0x3FF;
    uint32_t bit11     = (imm >> 11) & 0x1;
    uint32_t bits19_12 = (imm >> 12) & 0xFF;

    return (bit20            << 31) |
           (bits10_1         << 21) |
           (bit11            << 20) |
           (bits19_12        << 12) |
           ((uint32_t)rd     << 7)  |
           ((uint32_t)opcode);
}

uint32_t encode_u(int32_t imm20, uint8_t rd, uint8_t opcode) {
    /* imm20 occupies bits 31:12 directly (upper 20 bits) */
    uint32_t imm = (uint32_t)(imm20 & 0xFFFFF);
    return (imm              << 12) |
           ((uint32_t)rd     << 7)  |
           ((uint32_t)opcode);
}

