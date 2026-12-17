/* Symbol table */
#include <string.h>
#include <stdio.h>
#include "assembler.h"
#include "symbol_table.h"
#include "utils.h"

void add_symbol(char *name, int address, int type) {
    /* check if symbol already exists */
    if (find_symbol(name) != NULL) {
        print_error("Symbol already defined");
        return;
    }
    
    strcpy(symbol_table[symbol_count].name, name);
    symbol_table[symbol_count].address = address;
    symbol_table[symbol_count].type = type;
    symbol_table[symbol_count].is_entry = 0;
    symbol_count++;
}

struct symbol *find_symbol(char *name) {
    int i;
    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return &symbol_table[i];
        }
    }
    return NULL;
}