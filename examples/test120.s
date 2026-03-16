# ~120+ line RISC-V test
# Focus: lots of arithmetic-style operations over many temporaries.

        .text
        .globl  main

main:
        addi x1,  x0, 1
        addi x2,  x0, 2
        addi x3,  x0, 3
        addi x4,  x0, 4
        addi x5,  x0, 5
        addi x6,  x0, 6
        addi x7,  x0, 7
        addi x8,  x0, 8
        addi x9,  x0, 9
        addi x10, x0, 10
        addi x11, x0, 11
        addi x12, x0, 12
        addi x13, x0, 13
        addi x14, x0, 14
        addi x15, x0, 15
        addi x16, x0, 16
        addi x17, x0, 17
        addi x18, x0, 18
        addi x19, x0, 19
        addi x20, x0, 20

        add  x21, x1,  x2
        add  x22, x3,  x4
        add  x23, x5,  x6
        add  x24, x7,  x8
        add  x25, x9,  x10
        add  x26, x11, x12
        add  x27, x13, x14
        add  x28, x15, x16
        add  x29, x17, x18
        add  x30, x19, x20

        sub  x1,  x21, x22
        sub  x2,  x23, x24
        sub  x3,  x25, x26
        sub  x4,  x27, x28
        sub  x5,  x29, x30

        and  x6,  x21, x23
        and  x7,  x22, x24
        and  x8,  x23, x25
        and  x9,  x24, x26
        and  x10, x25, x27

        or   x11, x21, x23
        or   x12, x22, x24
        or   x13, x23, x25
        or   x14, x24, x26
        or   x15, x25, x27

        xor  x16, x21, x23
        xor  x17, x22, x24
        xor  x18, x23, x25
        xor  x19, x24, x26
        xor  x20, x25, x27

        addi x21, x21, 1
        addi x22, x22, 2
        addi x23, x23, 3
        addi x24, x24, 4
        addi x25, x25, 5
        addi x26, x26, 6
        addi x27, x27, 7
        addi x28, x28, 8
        addi x29, x29, 9
        addi x30, x30, 10

        add  x1,  x1,  x21
        add  x2,  x2,  x22
        add  x3,  x3,  x23
        add  x4,  x4,  x24
        add  x5,  x5,  x25
        add  x6,  x6,  x26
        add  x7,  x7,  x27
        add  x8,  x8,  x28
        add  x9,  x9,  x29
        add  x10, x10, x30

        sub  x11, x11, x21
        sub  x12, x12, x22
        sub  x13, x13, x23
        sub  x14, x14, x24
        sub  x15, x15, x25
        sub  x16, x16, x26
        sub  x17, x17, x27
        sub  x18, x18, x28
        sub  x19, x19, x29
        sub  x20, x20, x30

        and  x1,  x1,  x11
        and  x2,  x2,  x12
        and  x3,  x3,  x13
        and  x4,  x4,  x14
        and  x5,  x5,  x15

        or   x6,  x6,  x16
        or   x7,  x7,  x17
        or   x8,  x8,  x18
        or   x9,  x9,  x19
        or   x10, x10, x20

        xor  x11, x11, x1
        xor  x12, x12, x2
        xor  x13, x13, x3
        xor  x14, x14, x4
        xor  x15, x15, x5

        addi x0, x0, 0   # no-op to end

