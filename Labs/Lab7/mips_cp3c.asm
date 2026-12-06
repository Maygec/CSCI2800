addi $t7,$zero,15
li $t0, 1   # First Fibonacci number
li $t1, 1   # Second Fibonacci number
li $t2, 0   # Loop counter i = 0

loop: 
beq  $t2, $t7, end #End loop once i = N (10)

move $a0, $t0
li $v0, 1        
syscall

li $a0, 32 #ASCII char for space
li $v0, 11 
syscall #Print space

add $t3, $t0, $t1 #Add the previous two numbers
move $t0, $t1 #Move the first number
move $t1, $t3 #Move the second number

addi $t2, $t2, 1 #Add 1 to i

j loop

end: 
syscall
