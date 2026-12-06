PART:    sll $t8,$a1,2
         add $t8,$t8,$a0
         lw $t0,0($t8)
LOOP1:   sll $t8,$a1,2
         add $t8,$t8,$a0     # $t8 is the address of A[lo]
         lw $t1,0($t8)       # $t1 is the value of A[lo]
         bge $t1,$t0,LOOP2
         addi $a1,$a1,1      # can just keep using $a1 for lo
         j LOOP1
LOOP2:   sll $t9,$a2,2
         add $t9,$t9,$a0     # $t9 is the address of A[hi]
         lw $t2,0($t9)       # $t2 is the value of A[hi]
         ble $t2,$t0,END
         addi $a2,$a2,-1     # can just keep using $a2 for hi
         j LOOP2

END:     blt $a1,$a2,SWAP
         move $v0,$a2
         jr $ra

         # Huge efficiency available here. $t8 and $t9 already contain the addresses of
         # A[lo] and A[hi]. $t1 and $t2 already contain the values of A[lo] and A[hi].
         # So all we need to do is store them in the right spots.
SWAP:    sw $t1,0($t9)
         sw $t2,0($t8)
         j LOOP1
