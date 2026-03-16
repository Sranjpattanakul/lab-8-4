# Simple 20+ line RISC-V test
# Focus: arithmetic + simple control (no memory yet)

        .text
        .globl  main

main:
        addi    x1, x0, 0      # x1 = 0
        addi    x2, x0, 1      # x2 = 1
        addi    x3, x0, 2      # x3 = 2
        addi    x4, x0, 3      # x4 = 3

        add     x5, x1, x2     # x5 = 1
        add     x6, x2, x3     # x6 = 3
        add     x7, x3, x4     # x7 = 5

        sub     x8, x7, x6     # x8 = 2
        sub     x9, x6, x5     # x9 = 2

        and     x10, x7, x6
        or      x11, x7, x6
        xor     x12, x7, x6

        addi    x13, x0, 10
        addi    x14, x0, 0

loop_small:
        add     x14, x14, x2   # x14 += 1
        addi    x13, x13, -1   # countdown
        addi    x15, x0, 1
        add     x15, x15, x14

        addi    x16, x0, 0
        add     x16, x16, x13

        # Exit (environment-specific)
        addi    x17, x0, 0

