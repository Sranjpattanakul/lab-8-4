#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "assembler.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.s>\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    FILE *f = fopen(path, "r");
    if (!f) {
        perror("fopen");
        return 1;
    }

    /* Read all lines into a simple array of strings. */
    enum { MAX_LINES = 1024, MAX_LINE_LEN = 256 };
    static char buffers[MAX_LINES][MAX_LINE_LEN];
    const char *lines[MAX_LINES];
    size_t n = 0;

    while (n < MAX_LINES && fgets(buffers[n], MAX_LINE_LEN, f)) {
        /* Strip trailing newline for consistency with tests. */
        size_t len = strlen(buffers[n]);
        if (len > 0 && (buffers[n][len - 1] == '\n' || buffers[n][len - 1] == '\r')) {
            buffers[n][len - 1] = '\0';
        }
        lines[n] = buffers[n];
        n++;
    }
    fclose(f);

    uint32_t words[MAX_LINES] = {0};
    if (assemble_lines(lines, n, words) != 0) {
        fprintf(stderr, "Assembly failed\n");
        return 1;
    }

    for (size_t i = 0; i < n; i++) {
        /* Skip lines that parsed as empty/comment; those entries will be 0. */
        printf("%08x\n", words[i]);
    }

    return 0;
}

