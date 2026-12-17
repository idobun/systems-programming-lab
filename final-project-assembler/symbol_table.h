/*Symbol table management */
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

void add_symbol(char *name, int address, int type);
struct symbol *find_symbol(char *name);

#endif /* SYMBOL_TABLE_H */