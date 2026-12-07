.cpu arm926ej-s
.fpu softvfp
.text
.align 2
.global main

main:
    stmfd   sp!, {r4-r9, fp, lr}

    ldr     r0, =filename
    ldr     r1, =mode_r
    bl      fopen
    cmp     r0, #0                  @ check for fd
    beq     exit                    @ error
    mov     r5, r0
    ldr     r4, =counts             @ count array pointer to r4
    mov     r6, #0                  @ r6 = current number accumulator
    mov     r7, #0                  @ r7 = in_number flag (0 or 1)

read_chunk:
    @ n = fread(buf, 1, 4096, fp)
    ldr     r0, =buf
    mov     r1, #1
    mov     r2, #4096
    mov     r3, r5
    bl      fread
    cmp     r0, #0                  @ if fread reads nothing
    beq     eof_flush
    ldr     r1, =buf
    add     r2, r1, r0

loop:
    cmp     r1, r2
    beq     read_chunk
    ldrb    r3, [r1], #1
    sub     r0, r3, #'0'
    cmp     r0, #9
    bhi     digit_end               @ if r0 is not a digit

    add     r12, r6, r6, lsl #2     @ r12 = acc * 5
    add     r6, r0, r12, lsl #1     @ acc = new_digit + acc * 10
    mov     r7, #1
    b       loop

digit_end:
    cmp     r7, #0
    beq     loop
    ldr     r0, [r4, r6, lsl #2]
    add     r0, r0, #1
    str     r0, [r4, r6, lsl #2]
    mov     r6, #0
    mov     r7, #0
    b       loop

eof_flush:
    cmp     r7, #0                  @ handle last number
    beq     close_file
    ldr     r0, [r4, r6, lsl #2]
    add     r0, r0, #1
    str     r0, [r4, r6, lsl #2]

close_file:
    mov     r0, r5
    bl      fclose

@ Single pass over counts[0..999] (ignoring 0-count entries):
@   r0, r1, r2 = least 3 occurrences (1st, 2nd, 3rd)
@   r7, r8, r9 = least 3 indices     (1st, 2nd, 3rd)
find_min:
    mov     r6, #0                  @ i = 0
    mvn     r0, #0                  @ min1_cnt = 0xFFFFFFFF
    mvn     r1, #0                  @ min2_cnt = 0xFFFFFFFF
    mvn     r2, #0                  @ min3_cnt = 0xFFFFFFFF
    mov     r7, #0                  @ min1_idx
    mov     r8, #0                  @ min2_idx
    mov     r9, #0                  @ min3_idx

loop2:
    cmp     r6, #1000
    bge     calc_result
    ldr     r3, [r4, r6, lsl #2]    @ r3 = counts[i]
    cmp     r3, #0                  @ skip numbers that never appeared
    beq     next_2

    cmp     r3, r0
    blo     set_first
    cmp     r3, r1
    blo     set_second
    cmp     r3, r2
    blo     set_third
    b       next_2

set_first:
    mov     r2, r1                  @ 3rd = 2nd
    mov     r9, r8
    mov     r1, r0                  @ 2nd = 1st
    mov     r8, r7
    mov     r0, r3                  @ 1st = current
    mov     r7, r6
    b       next_2

set_second:
    mov     r2, r1                  @ 3rd = 2nd
    mov     r9, r8
    mov     r1, r3                  @ 2nd = current
    mov     r8, r6
    b       next_2

set_third:
    mov     r2, r3                  @ 3rd = current
    mov     r9, r6

next_2:
    add     r6, r6, #1
    b       loop2

calc_result:
    @ (r3:r2) = min1_idx * min2_idx * min3_idx
    umull   r2, r3, r7, r8          @ (r3:r2) = r7 * r8
    umull   r0, r1, r2, r9          @ (r1:r0) = lo * r9
    mla     r3, r9, r3, r1          @ hi = r9 * hi + carry
    mov     r2, r0                  @ lo = new_lo

print_ans:
    ldr     r0, =out_fmt            @ r0 = "%llu\n", (r2, r3) = 64-bit product
    bl      printf

exit:
    mov     r0, #0
    ldmfd   sp!, {r4-r9, fp, pc}

.data
filename:   .asciz "input"
mode_r:     .asciz "r"
out_fmt:    .asciz "%llu\n"

.bss
.align 2
counts:     .space 1000 * 4         @ 4000 bytes, zero-initialized
buf:        .space 4096
