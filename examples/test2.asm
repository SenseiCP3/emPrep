MOV R1, 3
MOV R2, 1
MOV R3, 0

loop:
ADD R3, R3, 10
SUB R1, R1, R2
JZ R1, done
JMP loop

done:
PRINT R3
HALT
