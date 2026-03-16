#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "../src/symbols.h"

static void test_add_and_find(void) {
    symbols_reset();
    assert(symbols_add("start", 0x0) == 0);
    assert(symbols_add("loop", 0x4) == 0);

    int32_t addr;
    assert(symbols_find("start", &addr) == 0);
    assert(addr == 0x0);
    assert(symbols_find("loop", &addr) == 0);
    assert(addr == 0x4);
}

static void test_missing_symbol(void) {
    symbols_reset();
    int32_t addr;
    assert(symbols_find("missing", &addr) == -1);
}

static void test_duplicate_symbol(void) {
    symbols_reset();
    assert(symbols_add("x", 0x0) == 0);
    assert(symbols_add("x", 0x4) == -1);
}

int main(void) {
    test_add_and_find();
    test_missing_symbol();
    test_duplicate_symbol();
    printf("test_symbols: all tests passed\n");
    return 0;
}

