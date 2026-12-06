main:
li $a0, 52
jal square
move $a0, $v0
li $v0, 1
syscall

li $v0, 10 #Ensures program will end (Lines 8 and 9)
syscall

square:
mult $a0, $a0
mflo $v0
jr $ra




