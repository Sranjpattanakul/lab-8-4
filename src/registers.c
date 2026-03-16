#include "registers.h"

int parse_register(const char *name) {
    if (!name) {
        return -1;
    }

    /* Expect exactly 'x' followed by 1–2 digits and nothing else */
    if (name[0] != 'x') {
        return -1;
    }

    int value = 0;
    int i = 1;

    if (name[i] < '0' || name[i] > '9') {
        return -1;
    }

    while (name[i] >= '0' && name[i] <= '9') {
        value = value * 10 + (name[i] - '0');
        i++;
        if (value > 31) {
            return -1;
        }
    }

    /* Reject any trailing characters */
    if (name[i] != '\0') {
        return -1;
    }

    if (value < 0 || value > 31) {
        return -1;
    }

    return value;
}
