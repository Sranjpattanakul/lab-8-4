#include <string.h>

#include "parser.h"

static const char *skip_space(const char *s) {
    while (*s && (*s == ' ' || *s == '\t')) {
        s++;
    }
    return s;
}

static void trim_trailing_space(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
}

static int is_line_empty_or_comment(const char *line) {
    const char *p = skip_space(line);
    return (*p == '\0' || *p == '#');
}

static const char *read_token(const char *p, char *out, size_t out_size) {
    size_t i = 0;
    p = skip_space(p);
    if (*p == '\0' || *p == '#') {
        return p;
    }
    while (*p && *p != ' ' && *p != '\t' && *p != ',' && *p != '#') {
        if (i + 1 < out_size) {
            out[i++] = *p;
        }
        p++;
    }
    out[i] = '\0';

    /* Skip trailing spaces and optional comma */
    p = skip_space(p);
    if (*p == ',') {
        p++;
    }
    return p;
}

int parse_line(const char *line, parsed_line_t *out) {
    if (!line || !out) {
        return -1;
    }

    if (is_line_empty_or_comment(line)) {
        return -1;
    }

    memset(out, 0, sizeof(*out));

    const char *p = skip_space(line);
    char token[MAX_TOKEN_LEN] = {0};

    /* First token could be a label (ending with :) or mnemonic */
    const char *after = read_token(p, token, sizeof(token));
    size_t len = strlen(token);

    if (len > 0 && token[len - 1] == ':') {
        /* Label present */
        token[len - 1] = '\0';
        strncpy(out->label, token, sizeof(out->label) - 1);
        out->label[sizeof(out->label) - 1] = '\0';

        p = after;
        p = skip_space(p);

        /* Next token must be mnemonic */
        after = read_token(p, token, sizeof(token));
        if (token[0] == '\0') {
            /* Line with only a label is considered invalid for now */
            return -1;
        }
    }

    /* token now holds mnemonic */
    strncpy(out->mnemonic, token, sizeof(out->mnemonic) - 1);
    out->mnemonic[sizeof(out->mnemonic) - 1] = '\0';

    p = after;
    out->num_operands = 0;

    while (*p && *p != '#' && out->num_operands < MAX_OPERANDS) {
        p = skip_space(p);
        if (*p == '\0' || *p == '#') {
            break;
        }

        char op[MAX_TOKEN_LEN] = {0};
        p = read_token(p, op, sizeof(op));
        if (op[0] == '\0') {
            break;
        }

        strncpy(out->operands[out->num_operands], op,
                sizeof(out->operands[out->num_operands]) - 1);
        out->operands[out->num_operands][MAX_TOKEN_LEN - 1] = '\0';
        trim_trailing_space(out->operands[out->num_operands]);
        out->num_operands++;
    }

    return 0;
}

