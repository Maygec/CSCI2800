.data
ARRAY: .word 14, 28, 32, 78, 23, 79, 85, 5, 90, 20, 21, 4, 62, 15, 70, 3, 11, 86, 61, 13 
N:     .word 13 
RESULT: .asciiz "Sum of odd numbers: "

.text
.globl main #Start at main

main:
la $t0, ARRAY #Load ARRAY in t0
lw $t1, N #Set t1 to value N
li $t2, 0 #Sum of numbers 
li $t3, 0 #Counter i = 0

LOOP:
beq $t3, $t1, END

lw $t4, 0($t0) #Load ARRAY value 
andi $t5, $t4, 1 #Check if Value is Odd
beqz $t5, SKIP #Do not Add to Sum if Even

add $t2, $t2, $t4 #Add Value

SKIP:
addi $t0, $t0, 4 #Move to Next Element
addi $t3, $t3, 1 #Counter + 1
j LOOP 

END:
li $v0, 4 #Print String Call
la $a0, RESULT #Load Result
syscall

li $v0, 1 #Print Integer Call
move $a0, $t2 #Move Result
syscall

li $v0, 10
syscall
