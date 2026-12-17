/* First pass */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "first_pass.h"
#include "utils.h"
#include "symbol_table.h"
#include "instructions.h"
#include "directives.h"

/* build symbol table */
int first_pass(FILE *fp) {
    char line[MAX_LINE + 1];
    char label[MAX_LABEL + 1];
    char *p, *token;
    struct symbol *sym;
    int opcode;
    char *src, *dst;
    char *comma;
    int mode, src_mode, dst_mode;
    
    while (fgets(line, MAX_LINE, fp)) {
        line_number++;
        line[strcspn(line, "\n")] = 0;
        
        p = line;
        skip_whitespace(&p);
        
        /* skip empty lines and comments */
        if (*p == '\0' || *p == ';') continue;
        
        /* check for label */
        label[0] = '\0';
        if (is_label(p)) {
            token = p;
            while (*p && *p != ':') p++;
            *p = '\0';
            strcpy(label, token);
            p++;
            skip_whitespace(&p);
        }
        
        /* handle directives */
        if (*p == '.') {
            p++;
            if (strncmp(p, "entry ", 6) == 0) {
                p += 6;
                skip_whitespace(&p);
                sym = find_symbol(p);
                if (sym) {
                    sym->is_entry = 1;
                }
            }
            else if (strncmp(p, "extern ", 7) == 0) {
                p += 7;
                skip_whitespace(&p);
                add_symbol(p, 0, SYMBOL_EXTERNAL);
            }
            else if (strncmp(p, "string ", 7) == 0) {
                if (label[0]) {
                    add_symbol(label, data_counter, SYMBOL_DATA);
                }
                p += 7;
                skip_whitespace(&p);
                process_string_directive(p);
            }
            else if (strncmp(p, "data ", 5) == 0) {
                if (label[0]) {
                    add_symbol(label, data_counter, SYMBOL_DATA);
                }
                p += 5;
                skip_whitespace(&p);
                process_data_directive(p);
            }
            else if (strncmp(p, "mat ", 4) == 0) {
                if (label[0]) {
                    add_symbol(label, data_counter, SYMBOL_DATA);
                }
                p += 4;
                skip_whitespace(&p);
                process_mat_directive(label, p);
            }
        }
        /* handle instructions */
        else if (*p) {
            if (label[0]) {
                add_symbol(label, instruction_counter, SYMBOL_CODE);
            }
            
            /* get opcode*/
            token = p;
            while (*p && !isspace(*p)) p++;
            if (*p) {
                *p = '\0';
                p++;
            }
            
            opcode = get_opcode(token);
            if (opcode >= 0) {
                instruction_counter++; /*first word */
                
                /* count additional words based on addressing modes */
                skip_whitespace(&p);
                if (*p) {
                    /* parse operands */
                    src = NULL;
                    dst = NULL;
                    
                    /* check if has comma */
                    comma = strchr(p, ',');
                    if (comma) {
                        *comma = '\0';
                        src = p;
                        dst = comma + 1;
                        skip_whitespace(&dst);
                    } else {
                        /* single operand */
                        dst = p;
                    }
                    
                    /* count words for source */
                    if (src) {
                        mode = get_addressing_mode(src);
                        if (mode != REGISTER) {
                            instruction_counter++;
                        }
                        if (mode == MATRIX) {
                            instruction_counter++; /* index registers */
                        }
                    }
                    
                    /* count words for destination */
                    if (dst) {
                        mode = get_addressing_mode(dst);
                        if (mode != REGISTER) {
                            instruction_counter++;
                        }
                        if (mode == MATRIX) {
                            instruction_counter++; /* index registers */
                        }
                    }
                    
                    /* if both are registers, they share a word */
                    if (src && dst) {
                        src_mode = get_addressing_mode(src);
                        dst_mode = get_addressing_mode(dst);
                        if (src_mode == REGISTER && dst_mode == REGISTER) {
                            instruction_counter++; /* shared register word */
                        }
                    }
                }
            } else {
                /* invalid instruction */
                print_error("Unknown instruction");
            }
        }
        /* label only lines */
        else if (label[0]) {
            add_symbol(label, instruction_counter, SYMBOL_CODE);
        }
    }
    
    return 0;
}