/* definitions and types */
#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdio.h>

/* Constants */
#define MAX_LINE 80
#define MAX_LABEL 30
#define MEMORY_SIZE 256
#define CODE_START 100

/* Opcodes */
#define MOV 0
#define CMP 1
#define ADD 2
#define SUB 3
#define NOT 4
#define CLR 5
#define LEA 6
#define INC 7
#define DEC 8
#define JMP 9
#define BNE 10
#define RED 11
#define PRN 12
#define JSR 13
#define RTS 14
#define STOP 15

/* Addressing modes */
#define IMMEDIATE 0
#define DIRECT 1
#define MATRIX 2
#define REGISTER 3

/* ARE values */
#define ABSOLUTE 0
#define RELOCATABLE 2
#define EXTERNAL 1

/* Symbol types */
#define SYMBOL_CODE 1
#define SYMBOL_DATA 2
#define SYMBOL_EXTERNAL 3
#define SYMBOL_ENTRY 4

/* Data structures */
struct symbol {
    char name[MAX_LABEL + 1];
    int address;
    int type;
    int is_entry;
};

struct ext_ref {
    char name[MAX_LABEL + 1];
    int address;
};

struct macro {
    char name[MAX_LABEL + 1];
    char lines[20][MAX_LINE + 1];
    int line_count;
};

/* Global variables declarations */
extern int instruction_counter;
extern int data_counter;
extern int line_number;
extern int errors_found;
extern int memory[MEMORY_SIZE];
extern int data_section[MEMORY_SIZE];
extern struct symbol symbol_table[100];
extern int symbol_count;
extern struct ext_ref external_refs[100];
extern int ext_ref_count;
extern struct macro macros[20];
extern int macro_count;

/* Main function */
int assemble_file(char *filename);

#endif /* ASSEMBLER_H */