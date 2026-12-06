.data
ARRAY: .space 400 #Space for 100 integers
SIZE:  .word 0 #Integer to Store Input                 
prompt: .asciiz "Enter an integer from 1 to 100: "  

.text
.globl main #Start at main

main:

get_input:
li $v0, 4  #Print String Call
la $a0, prompt #Load Prompt
syscall

li $v0, 5  #Read Integer Call
syscall 
move $t0, $v0 #Store input 

#Check if Input is Between 1 & 100
blt $t0, 1, get_input   # If Input < 1, Send Another Prompt
bgt $t0, 100, get_input # If Input > 100, Send Another Prompt

#Store the Input in SIZE
la $t1, SIZE #Load Space
sw $t0, 0($t1) #Store Input

# Calculate the Perfect squares and Store Values in ARRAY
li $t2, 1  #Counter i = 1
li $t3, 0  #Index = 0
la $t4, ARRAY #Load Address of ARRAY
move $t5, $t0 #Store Input Value

Square_LOOP:
bgt $t3, $t5, END 

mul $t6, $t2, $t2 #Perfect Square Calculation
sw $t6, 0($t4) #Store Value in ARRAY
addi $t4, $t4, 4 #Move to Next
addi $t2, $t2, 1 #Counter + 1
addi $t3, $t3, 1 #Index + 1
blt $t3, $t5, Square_LOOP #Continue loop

END:
li $v0, 10 
syscall
