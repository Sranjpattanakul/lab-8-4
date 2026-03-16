# ~50+ line RISC-V test
# Focus: arithmetic + simple counted loop + pseudo "array" indices (no loads/stores here)

        .text
        .globl  main

main:
        addi    x1, x0, 0      # sum = 0
        addi    x2, x0, 1      # i = 1
        addi    x3, x0, 10     # limit = 10

        addi    x4, x0, 2
        addi    x5, x0, 3
        addi    x6, x0, 4
        addi    x7, x0, 5

        add     x8, x4, x5
        add     x9, x6, x7
        sub     x10, x9, x8

        and     x11, x8, x9
        or      x12, x8, x9
        xor     x13, x8, x9

        addi    x14, x0, 1
        addi    x15, x0, -1
        add     x16, x14, x15

        addi    x17, x0, 100
        addi    x18, x0, 7
        sub     x19, x17, x18

        addi    x20, x0, 0
        addi    x21, x0, 1
        addi    x22, x0, 2
        addi    x23, x0, 3
        addi    x24, x0, 4
        addi    x25, x0, 5

loop_sum:
        add     x1, x1, x2     # sum += i
        addi    x2, x2, 1      # i++
        addi    x3, x3, -1     # countdown

        add     x20, x20, x21
        add     x21, x21, x22
        add     x22, x22, x23
        add     x23, x23, x24
        add     x24, x24, x25

        addi    x26, x0, 0
        add     x26, x26, x3

        addi    x27, x0, 1
        add     x27, x27, x26

        addi    x28, x0, 2
        add     x28, x28, x27

        addi    x29, x0, 3
        add     x29, x29, x28

        addi    x30, x0, 4
        add     x30, x30, x29

        addi    x31, x0, 5

        # loop guard (in your environment, add branch if implemented)
        # Here we just run fixed number of iterations when executed sequentially.

