msg:
  .asciiz "azazelabzula"

result:
  .zero 128

jal zero,main

vowels:
    .asciiz "aeiouy"

main:
    la a0,msg
    la a1,result
    jal ra,encode
    jal zero,program_end

encode:
    addi t0,a0,0
    addi t1,a1,0
    addi t2,zero,26

encode_loop:
    lbu t3,0(t0)
    beq t3,zero,encode_done
    la t4,vowels

check_vowel:
    lbu t5,0(t4)
    beq t5,zero,consonant
    beq t3,t5,vowel
    addi t4,t4,1
    jal zero,check_vowel

consonant:
    addi t2,t3,-96
    sb t3,0(t1)
    jal zero,advance

vowel:
    addi t4,t3,-97
    add t4,t4,t2
    addi t5,zero,26
    blt t4,t5,no_wrap
    addi t4,t4,-26

no_wrap:
    addi t4,t4,97
    sb t4,0(t1)

advance:
    addi t0,t0,1
    addi t1,t1,1
    jal zero,encode_loop

encode_done:
    sb zero,0(t1)
    jalr zero,ra,0

program_end:
    addi zero,zero,0
