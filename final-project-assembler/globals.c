/* Global variable definitions */
#include "assembler.h"

int instruction_counter;
int data_counter;
int line_number;
int errors_found;
int memory[MEMORY_SIZE];
int data_section[MEMORY_SIZE];
struct symbol symbol_table[100];
int symbol_count = 0;
struct ext_ref external_refs[100];
int ext_ref_count = 0;
struct macro macros[20];
int macro_count = 0;