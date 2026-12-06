.data
ARRAY: .word 78, 32, 28, 14, 23, 79, 85, 5, 90, 20, 21, 4, 62, 15, 70, 3, 11, 86, 61, 13 
N: .word 13 

.text
.globl main #Start at main

main:
la $a0, ARRAY #Load ARRAY in a0
li $a1, 0 #(lo)
li $a2, 12 #(hi) -> N - 1
jal qSort

li $v0, 10 
syscall 

qSort:
slt $t0, $a1, $a2 #lo < hi
beq $t0, $zero, RETURN 

addi $sp, $sp, -16 #Allocate space on stack
sw $ra, 12($sp) #Save Return Address
sw $s0, 8($sp) #Add things to stack
sw $s1, 4($sp)
sw $s2, 0($sp) 

move $s0, $a0  # Save Base Address
move $s1, $a1  #Save lo
move $s2, $a2 #Save hi

jal PART #Move to part
move $s3, $v0  #Save p value

#First Recrusive Call
move $a0, $s0 #Restore Base Address
move $a1, $s1 #Restore lo
move $a2, $s3 #P Value
jal qSort

#Second Recursive Call
move $a0, $s0 
move $a1, $s3 #P Value
addi $a1, $a1, 1 
move $a2, $s2 #Restore hi
jal qSort

lw $ra, 12($sp) #Remove from Stack
lw $s0, 8($sp) 
lw $s1, 4($sp)
lw $s2, 0($sp) 
addi $sp, $sp, 16 #Deallocate Stack

jr $ra

RETURN:
jr $ra

PART: 
sll $t0, $a1, 2 #Offset (Added)
add $t0, $a0, $t0 
lw $s1, 0($t0) #pivot = A[lo]

TRUE: #while (true)

Lo_Loop: #While (A[lo] < pivot)
sll $t0, $a1, 2 #Offset
add $t0, $a0, $t0 #Get A[lo]
lw $t2, 0($t0) #Load A[lo] into $t2
bge $t2, $s1, Hi_Loop #If !(A[lo] < pivot), go to Hi_Loop
addi $a1, $a1, 1 #lo++
j Lo_Loop

Hi_Loop: #While (A[hi] > pivot)
sll $t1, $a2, 2 #Offset
add $t1, $a0, $t1 #Get A[hi]
lw $t3, 0($t1) #Load A[hi] into $t3
ble $t3, $s1, Check_RETURN #If !(A[hi] > pivot), go to Check_RETURN
addi $a2, $a2, -1 #hi--
j Hi_Loop

Check_RETURN:
bge $a1, $a2, RETURN_HI

lw $t2, 0($t0) #A[lo]
lw $t3, 0($t1) #A[hi]
sw $t3, 0($t0) #Store A[hi] into A[lo]
sw $t2, 0($t1) #Store A[lo] into A[hi]

j TRUE

RETURN_HI:
move $v0, $a2 #Return hi
jr $ra







