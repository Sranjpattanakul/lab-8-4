#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

uint32_t encode_r(uint8_t funct7, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t rd, uint8_t opcode);

uint32_t encode_i(int32_t imm12, uint8_t rs1,
                  uint8_t funct3, uint8_t rd, uint8_t opcode);

uint32_t encode_s(int32_t imm12, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t opcode);

uint32_t encode_b(int32_t imm13, uint8_t rs2, uint8_t rs1,
                  uint8_t funct3, uint8_t opcode);

uint32_t encode_j(int32_t imm21, uint8_t rd, uint8_t opcode);

uint32_t encode_u(int32_t imm20, uint8_t rd, uint8_t opcode);

#endif /* ENCODE_H */

