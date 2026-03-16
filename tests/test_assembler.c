#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "../src/assembler.h"

int main(void) {
    const char *lines[] = {
        "add x1, x2, x3",
        "addi x1, x2, 4",
    };
    uint32_t words[2] = {0};

    int rc = assemble_lines(lines, 2, words);
    assert(rc == 0);

    /* Expected encodings (same as test_encode) */
    assert(words[0] == 0x003100B3); /* add x1, x2, x3 */
    assert(words[1] == 0x00410093); /* addi x1, x2, 4 */

    printf("test_assembler: all tests passed\n");
    return 0;
}

