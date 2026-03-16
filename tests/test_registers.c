#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "registers.h"

static void test_valid_registers(void) {
    assert(parse_register("x0") == 0);
    assert(parse_register("x5") == 5);
    assert(parse_register("x10") == 10);
    assert(parse_register("x31") == 31);
}

static void test_invalid_registers(void) {
    assert(parse_register(NULL) == -1);
    assert(parse_register("") == -1);
    assert(parse_register("x") == -1);
    assert(parse_register("x32") == -1);
    assert(parse_register("x-1") == -1);
    assert(parse_register("x3a") == -1);
    assert(parse_register("y5") == -1);
    assert(parse_register("x5 ") == -1);
    assert(parse_register(" x5") == -1);
}

int main(void) {
    test_valid_registers();
    test_invalid_registers();
    printf("test_registers: all tests passed\n");
    return 0;
}
