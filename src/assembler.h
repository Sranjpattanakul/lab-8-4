#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdint.h>
#include <stddef.h>

int assemble_lines(const char **lines, size_t num_lines, uint32_t *out_words);

#endif /* ASSEMBLER_H */

