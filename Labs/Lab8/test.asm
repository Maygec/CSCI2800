.data
ARRAY: .word 78, 32, 28, 14, 23, 79, 85, 5, 90, 20, 21, 4, 62, 15, 70, 3, 11, 86, 61, 13 
N: .word 13 

.text
.globl main #Start at main

main:
la $a0, ARRAY #Load ARRAY in a0
li $a1, 0 #(lo)
li $a2, 12 #(hi) -> N - 1
jal QSORT

li $v0, 10 
syscall 

QSORT: blt $a1,$a2,CONT
 jr $ra
 
CONT: addi $sp,$sp,-16
 sw $ra,12($sp)
 sw $s0,8($sp) # p
 sw $s1,4($sp) # lo
 sw $s2,0($sp) # hi
 move $s1,$a1
 move $s2,$a2
 jal PART
 
 move $s0,$v0
 move $a1,$s1
 move $a2,$s0
 jal QSORT
 
 addi $a1,$s0,1
 move $a2,$s2
 jal QSORT
 
 lw $s2,0($sp)
 lw $s1,4($sp)
 lw $s0,8($sp)
 lw $ra,12($sp)
 addi $sp,$sp,16
 jr $ra
 
PART: sll $t8,$a1,2
 add $t8,$t8,$a0
 lw $t0,0($t8)
 
LOOP1: sll $t8,$a1,2
 add $t8,$t8,$a0
 lw $t1,0($t8)
 bge $t1,$t0,LOOP2
 addi $a1,$a1,1
 j LOOP1
 
LOOP2: sll $t9,$a2,2
 add $t9,$t9,$a0
 lw $t2,0($t9)
 ble $t2,$t0,END
 addi $a2,$a2,-1
 j LOOP2
 
END: blt $a1,$a2,SWAP
 move $v0,$a2
 jr $ra
 
SWAP: sw $t1,0($t9)
 sw $t2,0($t8)
 j LOOP1
 
 