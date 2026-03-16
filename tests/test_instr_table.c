#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/instr_table.h"

static void test_find_add(void) {
    const instr_desc_t *d = find_instruction("add");
    assert(d != NULL);
    assert(strcmp(d->name, "add") == 0);
    assert(d->format == FMT_R);
    assert(d->opcode == 0x33);
    assert(d->funct3 == 0x0);
    assert(d->funct7 == 0x00);
}

static void test_find_addi(void) {
    const instr_desc_t *d = find_instruction("addi");
    assert(d != NULL);
    assert(d->format == FMT_I);
    assert(d->opcode == 0x13);
}

static void test_unknown(void) {
    const instr_desc_t *d = find_instruction("doesnotexist");
    assert(d == NULL);
}

int main(void) {
    test_find_add();
    test_find_addi();
    test_unknown();
    printf("test_instr_table: all tests passed\n");
    return 0;
}

