# lab09.asm

.data
txt1:   .asciiz " --> '1' bits: "
newline:.asciiz "\n"

zerotxt:.asciiz "-"
onetxt: .asciiz "$"

secret: .word 0x00020000, 0x40070000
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
        .word 0x00000000     # indicates end of secret data
        
secret2:.word 0x7808301c, 0x30363063
        .word 0x337f7f63, 0x8000737f
        .word 0x36303c3f, 0x36303333
        .word 0x737f8000, 0x7e3e3763
        .word 0x3c60363e, 0x3303737e
        .word 0x00000000     # indicates end of secret2 data
        
secret3: .word 0x0ff03c3c, 0xf00ff00f, 0x3c3c0ff0, 0x00000000

###################################################################
.text
.globl printb
.globl bcount
.globl main

j main

###################################################################
# The printb procedure prints either the zerotxt or onetxt string
# based on input parameter $a1 -- change zerotxt and onetext above
#
printb: beq  $a1,$zero,isZero   # Branch instruction
        la   $a0,onetxt         # Load address of "1"
        li   $v0,4              # Print String
        syscall
        jr   $ra

isZero: la   $a0,zerotxt        # Load address of "0"
        li   $v0,4              # Print String
        syscall
        jr   $ra

###################################################################
# The bcount function counts the number of "one" bits in the given
# input parameter $a0 (32-bit word), returning this count in $v0
#
# The function also prints each bit via the printb procedure
#
bcount:
    addi $sp, $sp, -16         # Allocate space for $a0, $ra, and $a2
    sw   $a0, 0($sp)           # Save input word
    sw   $ra, 4($sp)           # Save return address
    sw   $a2, 8($sp)           # Save width
    
    li   $t1, 32               # $t1 = total bit positions
    li   $t0, 0                # $t0 = count of '1' bits

    lw $t4, 8($sp)  		# line width
    move $t5, $a2              # $t5 = width counter (how many bits to print)
    
loop:
    li   $t3, 0x80000000       # $t3 = mask for leftmost bit
    and  $a1, $a0, $t3         # $a1 = current bit

    # Only print and count if width > 0
    beq  $t5, $zero, skip_print
    move $t7, $a0
    jal  printb
    move $a0, $t7
    beq  $a1, $zero, skip_count
    addi $t0, $t0, 1           # Increment count of '1' bits
    
skip_count:
    addi $t5, $t5, -1          # Decrement width counter
    
skip_print:
    sll  $a0, $a0, 1           # Shift left for next bit
    addi $t1, $t1, -1          # Decrement loop counter
    addi $t4, $t4, -1
    bne  $t1, $zero, finish
    bne  $t4, $zero, loop
    
finish:
    move $t7, $a0
    # Print arrow and label
    la   $a0, txt1
    li   $v0, 4
    syscall

    # Print count of '1' bits
    move $a0, $t0
    li   $v0, 1
    syscall

    # Print newline
    la   $a0, newline
    li   $v0, 4
    syscall
    move $a0, $t7
    bne  $t1, $zero, loop

    move $v0, $t0              # Return count
    lw   $a2, 8($sp)           # Restore width
    lw   $ra, 4($sp)
    lw   $a0, 0($sp)
    addi $sp, $sp, 16
    jr   $ra

###################################################################
#
main:   addi $sp,$sp,-12
        sw   $a0,0($sp)      # save register $a0 on the stack
        sw   $a1,4($sp)      # save register $a1 on the stack
        sw   $ra,8($sp)      # save return address $ra on the stack

#        li   $a0,8192        # test bcount procedure
#        jal  bcount
#        j    done

        la   $s1,secret2
        
repeat: lw   $a0,0($s1)
        beq  $a0,$zero,done
        li $a2, 16	#set width - secret2 = 16
        jal  bcount
        
advance: 
        addi $s1,$s1,4       # advance to the next word
        j    repeat

done:   lw   $ra,8($sp)
        lw   $a1,4($sp)
        lw   $a0,0($sp)
        addi $sp,$sp,12

