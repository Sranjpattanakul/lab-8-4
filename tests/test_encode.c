#include <assert.h>
#include <stdio.h>

#include "../src/encode.h"

static void test_encode_r_add(void) {
    /* add x1, x2, x3 => rd=1, rs1=2, rs2=3, funct3=0, funct7=0, opcode=0x33 */
    uint32_t insn = encode_r(0x00, 3, 2, 0x0, 1, 0x33);
    assert(insn == 0x003100B3);
}

static void test_encode_i_addi(void) {
    /* addi x1, x2, 4 => imm=4, rs1=2, rd=1, funct3=0, opcode=0x13 */
    uint32_t insn = encode_i(4, 2, 0x0, 1, 0x13);
    assert(insn == 0x00410093);
}

int main(void) {
    test_encode_r_add();
    test_encode_i_addi();
    printf("test_encode: all tests passed\n");
    return 0;
}

