    .section .crt0, "ax"
    .arm
    .global _start
_start:
    b       init
    .space  156                 @ logo (vazio: o emulador nao exige)
    .ascii  "GBAEMUTEST\0\0"    @ titulo
    .ascii  "TEST"              @ codigo
    .ascii  "00"
    .byte   0x96, 0, 0
    .space  7
    .byte   0, 0                @ versao, checksum (preenchido no build)
    .space  2

init:
    mov     r0, #0x12           @ modo IRQ
    msr     cpsr_c, r0
    ldr     sp, =0x03007FA0
    mov     r0, #0x1F           @ modo System
    msr     cpsr_c, r0
    ldr     sp, =0x03007F00
    ldr     r0, =__bss_start
    ldr     r1, =__bss_end
    mov     r2, #0
1:  cmp     r0, r1
    strlo   r2, [r0], #4
    blo     1b
    ldr     r0, =0x03007FFC
    ldr     r1, =irq_handler
    str     r1, [r0]
    ldr     r0, =main
    mov     lr, pc
    bx      r0
2:  b       2b

    .global irq_handler
    .type irq_handler, %function
irq_handler:
    mov     r0, #0x04000000
    add     r0, r0, #0x200
    ldrh    r1, [r0, #2]        @ IF
    strh    r1, [r0, #2]        @ reconhece
    ldr     r2, =0x03007FF8
    ldrh    r3, [r2]
    orr     r3, r3, r1
    strh    r3, [r2]
    bx      lr

    .global arm_alu_test
    .type arm_alu_test, %function
arm_alu_test:                   @ retorna 0 se tudo certo
    stmfd   sp!, {r4-r8, lr}
    mov     r0, #0
    mvn     r1, #0              @ carry e ADC
    adds    r2, r1, #1
    adc     r3, r2, #0
    cmp     r3, #1
    orrne   r0, r0, #1
    mov     r1, #1              @ deslocamentos
    mov     r2, r1, ror #1
    cmp     r2, #0x80000000
    orrne   r0, r0, #2
    movs    r3, r2, lsl #1
    orrcc   r0, r0, #4
    mov     r4, #32             @ LSR por registrador = 32
    mvn     r5, #0
    movs    r6, r5, lsr r4
    cmp     r6, #0
    orrne   r0, r0, #8
    ldr     r1, =0x03007000     @ STM/LDM
    mov     r4, #11
    mov     r5, #22
    mov     r6, #33
    stmia   r1!, {r4-r6}
    ldmdb   r1!, {r6-r8}
    cmp     r6, #11
    orrne   r0, r0, #16
    cmp     r8, #33
    orrne   r0, r0, #32
    ldr     r2, =0x44332211     @ LDR desalinhado rotaciona
    str     r2, [r1]
    ldr     r3, [r1, #1]
    ldr     r4, =0x11443322
    cmp     r3, r4
    orrne   r0, r0, #64
    mvn     r2, #1              @ -2 * 3 com sinal (64 bits)
    mov     r3, #3
    smull   r4, r5, r2, r3
    cmn     r4, #6
    orrne   r0, r0, #128
    cmn     r5, #1
    orrne   r0, r0, #256
    ldr     r1, =0x03007000     @ LDRSH / LDRSB
    ldr     r2, =0x8081
    strh    r2, [r1]
    ldrsh   r3, [r1]
    ldr     r4, =0xFFFF8081
    cmp     r3, r4
    orrne   r0, r0, #512
    ldrsb   r3, [r1]
    ldr     r4, =0xFFFFFF81
    cmp     r3, r4
    orrne   r0, r0, #1024
    ldmfd   sp!, {r4-r8, lr}
    bx      lr
    .ltorg
