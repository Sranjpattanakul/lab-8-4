#ifndef REGISTERS_H
#define REGISTERS_H

/* Parse a register name like "x5" into its numeric index.
 * Returns 0–31 on success, or -1 for invalid input.
 */
int parse_register(const char *name);

#endif /* REGISTERS_H */

