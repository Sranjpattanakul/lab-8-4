#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stdint.h>

int symbols_add(const char *name, int32_t addr);
int symbols_find(const char *name, int32_t *out_addr);
void symbols_reset(void);

#endif /* SYMBOLS_H */

