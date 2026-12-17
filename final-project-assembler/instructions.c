/* Instruction parsing */
#include <string.h>
#include "assembler.h"
#include "instructions.h"
#include "utils.h"

/* Instruction lookup table */
struct instruction_entry {
    char *mnemonic;
    int opcode;
};

static struct instruction_entry instruction_table[] = {
    {"mov", MOV},
    {"cmp", CMP},
    {"add", ADD},
    {"sub", SUB},
    {"not", NOT},
    {"clr", CLR},
    {"lea", LEA},
    {"inc", INC},
    {"dec", DEC},
    {"jmp", JMP},
    {"bne", BNE},
    {"red", RED},
    {"prn", PRN},
    {"jsr", JSR},
    {"rts", RTS},
    {"stop", STOP}
};

int get_opcode(char *mnemonic) {
    int i;
    int table_size = sizeof(instruction_table) / sizeof(instruction_table[0]);
    
    for (i = 0; i < table_size; i++) {
        if (strcmp(mnemonic, instruction_table[i].mnemonic) == 0) {
            return instruction_table[i].opcode;
        }
    }
    return -1;
}

int get_addressing_mode(char *operand) {
    if (operand[0] == '#') return IMMEDIATE;
    if (is_register(operand)) return REGISTER;
    if (strchr(operand, '[')) return MATRIX;
    return DIRECT;
}