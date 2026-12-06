add $a0, $zero, $zero
addi $t0, $zero, 0
addi $t7, $zero, 100
loop:
addi $t0,$t0,1
add $a0,$a0,$t0
bne $t0,$t7,loop
addi $v0,$zero,1
syscall
#Loop repeats 5 times before. Changing the number 5 in line 3 to 100 should add up the first 100 integers. 