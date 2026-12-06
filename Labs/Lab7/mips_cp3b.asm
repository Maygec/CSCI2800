add $a0, $zero, $zero
addi $t0, $zero, -1 #Change to -1 since 0 is even and -1 is odd; -1 is used so that 1 will be the first value added
addi $t7, $zero, 199 #Change to 199 to get the first 100 odd integers
loop:
addi $t0,$t0,2 #Change to 2 so that the loop increments by 2 
add $a0,$a0,$t0  
blt $t0,$t7,loop #Change loop type due to arithemic overflow error
addi $v0,$zero,1
syscall