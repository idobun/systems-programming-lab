; Matrix operations example
MAIN:   mov MAT1[r2][r5], r1
        add r3, MAT1[r1][r6]
        sub MAT2[r0][r0], r4
        lea MAT1, r7
        inc r2
        cmp r2, #5
        bne MAIN
        stop

; Matrix definitions
MAT1:   .mat [3][3] 1, 2, 3, 4, 5, 6, 7, 8, 9
MAT2:   .mat [2][4] 10, 20, 30, 40, 50, 60, 70, 80
SIZE:   .data 9
