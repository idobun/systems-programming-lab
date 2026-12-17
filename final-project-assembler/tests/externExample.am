; File that uses external symbols
.entry LOOP
.entry LENGTH
.extern L3
.extern W

MAIN:   mov r2, W
        add r2, STR
LOOP:   jmp W
        prn #48        ; ASCII '0'
        sub r1, r4
        inc K
        mov L3, r3
        bne L3
END:    stop

STR:    .string "abcdef"
LENGTH: .data 6, -9, 15
K:      .data 22
