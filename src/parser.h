#ifndef PARSER_H
#define PARSER_H

#define MAX_TOKEN_LEN 64
#define MAX_OPERANDS  3

typedef struct {
    char label[MAX_TOKEN_LEN];      /* Empty string if no label */
    char mnemonic[MAX_TOKEN_LEN];   /* Instruction mnemonic */
    char operands[MAX_OPERANDS][MAX_TOKEN_LEN];
    int  num_operands;
} parsed_line_t;

/* Parse a single line of assembly.
 * Returns 0 on success, -1 if the line is empty/comment/invalid.
 */
int parse_line(const char *line, parsed_line_t *out);

#endif /* PARSER_H */

