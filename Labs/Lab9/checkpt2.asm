# lab09.asm

.data
txt1:    .asciiz " --> '1' bits: "
newline: .asciiz "\n"

zerotxt: .asciiz "-"
onetxt:  .asciiz "$"

secret:  .word 0x00020000, 0x40070000
         .word 0x60048000, 0x90044000
         .word 0x88044000, 0x84043f00
         .word 0x820400c0, 0x8189807e
         .word 0x8233c003, 0x4461803e
         .word 0x248823d0, 0x150003d0
         .word 0xe600f020, 0x89006120
         .word 0x45000040, 0x250000c0
         .word 0x16000030, 0x0c000188
         .word 0x08000244, 0x1000043c
         .word 0x20000200, 0x20000100
         .word 0x20ff0100, 0x1300c200
         .word 0x12002180, 0x3c001fe0
         .word 0x00000000     # end marker

secret2: .word 0x7808301c, 0x30363063
         .word 0x337f7f63, 0x8000737f
         .word 0x36303c3f, 0x36303333
         .word 0x737f8000, 0x7e3e3763
         .word 0x3c60363e, 0x3303737e
         .word 0x00000000     # end marker

secret3: .word 0x0ff03c3c, 0xf00ff00f, 0x3c3c0ff0, 0x00000000

###################################################################
.text
.globl printb
.globl bcount
.globl main

j main

###################################################################
# printb: prints "-" for 0 bit, "$" for 1 bit (based on $a1)
#
printb:
    beq  $a1, $zero, isZero
    la   $a0, onetxt
    li   $v0, 4
    syscall
    jr   $ra

isZero:
    la   $a0, zerotxt
    li   $v0, 4
    syscall
    jr   $ra

###################################################################
# bcount: processes exactly 32 bits of $a0.
# - Prints bits in lines of $a2 width (e.g., 16 + 16).
# - Prints " --> '1' bits: " followed by the per-line count after each line.
# - Returns total '1' bits in $v0.
#
bcount:
    addi $sp, $sp, -16
    sw   $a0, 0($sp)           # save input word
    sw   $ra, 4($sp)           # save return address
    sw   $a2, 8($sp)           # save width (bits per line)

    li   $t1, 32               # remaining bits in the word
    li   $t0, 0                # total '1' bit count
    move $t5, $a2              # line width counter
    li   $t6, 0                # per-line '1' bit count

loop:
    li   $t3, 0x80000000       # mask for leftmost bit
    and  $a1, $a0, $t3         # current bit in $a1

    # Print the bit
    move $t7, $a0
    jal  printb
    move $a0, $t7

    # Count if it's a '1'
    beq  $a1, $zero, skip_inc
    addi $t0, $t0, 1
    addi $t6, $t6, 1
    
skip_inc:

    # Advance to next bit
    sll  $a0, $a0, 1
    addi $t1, $t1, -1
    addi $t5, $t5, -1

    # End of line (either width exhausted or 32 bits done)
    beq  $t5, $zero, endline
    beq  $t1, $zero, endline
    j    loop

endline:
    # Print arrow and per-line count
    la   $a0, txt1
    li   $v0, 4
    syscall

    move $a0, $t6
    li   $v0, 1
    syscall

    la   $a0, newline
    li   $v0, 4
    syscall

    # Reset per-line counter and width for next line
    li   $t6, 0
    beq  $t1, $zero, finish    # if 32 bits processed, finish
    lw   $t5, 8($sp)           # reload width ($a2) for next line
    j    loop

finish:
    move $v0, $t0              # return total '1' count

    lw   $a2, 8($sp)
    lw   $ra, 4($sp)
    lw   $a0, 0($sp)
    addi $sp, $sp, 16
    jr   $ra

###################################################################
# main: iterates through secret2 and calls bcount on each word.
#       Splits each word into two 16-bit lines (set $a2 = 16).
#
main:
    addi $sp, $sp, -12
    sw   $a0, 0($sp)
    sw   $a1, 4($sp)
    sw   $ra, 8($sp)

    la   $s1, secret2

repeat:
    lw   $a0, 0($s1)
    beq  $a0, $zero, done
    li   $a2, 16               # bits per line
    jal  bcount

advance:
    addi $s1, $s1, 4
    j    repeat

done:
    lw   $ra, 8($sp)
    lw   $a1, 4($sp)
    lw   $a0, 0($sp)
    addi $sp, $sp, 12
