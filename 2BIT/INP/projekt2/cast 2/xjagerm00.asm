msg:
  .asciiz "michaljager"

result:
  .zero 128
  
    la   t0, msg
    la   t1, result

    li t3, 26              
    li t5, 122
   
loop:
    lb   t2, 0(t0)          
    beq  t2, zero, done 

    li t4, 97
    beq t2, t4, samohlaska

    li t4, 101
    beq t2, t4, samohlaska

    li t4, 105
    beq t2, t4, samohlaska

    li t4, 111
    beq t2, t4, samohlaska

    li t4, 117
    beq t2, t4, samohlaska

    li t4, 121
    beq t2, t4, samohlaska

    addi t3, t2, 0
    addi t3, t3, -96
    j store
    
samohlaska:
    add t2, t2, t3
    bgt t2, t5, zarovnanie
    j store
zarovnanie:
    addi t2, t2, -26
              
store:
    sb   t2, 0(t1)          
    addi t0, t0, 1          
    addi t1, t1, 1          
    j    loop               
done:
    