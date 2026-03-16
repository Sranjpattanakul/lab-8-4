#include <string.h>

#include "symbols.h"

#define MAX_SYMBOLS 256

typedef struct {
    char    name[64];
    int32_t addr;
    int     in_use;
} symbol_entry_t;

static symbol_entry_t g_symbols[MAX_SYMBOLS];

void symbols_reset(void) {
    memset(g_symbols, 0, sizeof(g_symbols));
}

int symbols_add(const char *name, int32_t addr) {
    if (!name || name[0] == '\0') {
        return -1;
    }
    /* Check for duplicate */
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (g_symbols[i].in_use && strcmp(g_symbols[i].name, name) == 0) {
            return -1;
        }
    }
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (!g_symbols[i].in_use) {
            strncpy(g_symbols[i].name, name, sizeof(g_symbols[i].name) - 1);
            g_symbols[i].name[sizeof(g_symbols[i].name) - 1] = '\0';
            g_symbols[i].addr = addr;
            g_symbols[i].in_use = 1;
            return 0;
        }
    }
    return -1;
}

int symbols_find(const char *name, int32_t *out_addr) {
    if (!name || !out_addr) {
        return -1;
    }
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (g_symbols[i].in_use && strcmp(g_symbols[i].name, name) == 0) {
            *out_addr = g_symbols[i].addr;
            return 0;
        }
    }
    return -1;
}

