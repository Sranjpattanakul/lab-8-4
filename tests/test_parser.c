#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Use a relative path so IDEs can find the header without extra config. */
#include "../src/parser.h"

static void test_simple_mnemonic(void) {
    parsed_line_t pl;
    assert(parse_line("add x1, x2, x3", &pl) == 0);
    assert(strcmp(pl.label, "") == 0);
    assert(strcmp(pl.mnemonic, "add") == 0);
    assert(pl.num_operands == 3);
    assert(strcmp(pl.operands[0], "x1") == 0);
    assert(strcmp(pl.operands[1], "x2") == 0);
    assert(strcmp(pl.operands[2], "x3") == 0);
}

static void test_label_and_instruction(void) {
    parsed_line_t pl;
    assert(parse_line("loop: addi x1, x1, 1", &pl) == 0);
    assert(strcmp(pl.label, "loop") == 0);
    assert(strcmp(pl.mnemonic, "addi") == 0);
    assert(pl.num_operands == 3);
    assert(strcmp(pl.operands[0], "x1") == 0);
    assert(strcmp(pl.operands[1], "x1") == 0);
    assert(strcmp(pl.operands[2], "1") == 0);
}

static void test_comment_and_whitespace(void) {
    parsed_line_t pl;
    assert(parse_line("   # just a comment", &pl) == -1);
    assert(parse_line("   ", &pl) == -1);
    assert(parse_line("\t\t# comment", &pl) == -1);
}

static void test_trailing_comment(void) {
    parsed_line_t pl;
    assert(parse_line("add x1, x2, x3   # comment", &pl) == 0);
    assert(strcmp(pl.mnemonic, "add") == 0);
    assert(pl.num_operands == 3);
    assert(strcmp(pl.operands[0], "x1") == 0);
    assert(strcmp(pl.operands[1], "x2") == 0);
    assert(strcmp(pl.operands[2], "x3") == 0);
}

int main(void) {
    test_simple_mnemonic();
    test_label_and_instruction();
    test_comment_and_whitespace();
    test_trailing_comment();
    printf("test_parser: all tests passed\n");
    return 0;
}

