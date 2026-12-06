gdc:
bne $a1, $zero, Continue #if (b == 0)
move $t0, $a0 #return a
jr $ra

Continue:
move $t0, $a1 #int i = b

loop:
div $a0, $t0 #a%i
mfhi $t1
bne $t1, $zero, Sub

div $a1, $t0 #b%i
mfhi $t1
bne $t1, $zero, Sub

j done

Sub: 
addi $t0, $t0, -1
j loop

done: 
move $v0, $t0
jr $ra


