/* Second pass */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "second_pass.h"
#include "utils.h"
#include "symbol_table.h"
#include "instructions.h"

/* second pass generate code */
int second_pass(FILE *fp, char *filename) {
    char line[MAX_LINE + 1];
    char *p, *token;
    int address = CODE_START;
    struct symbol *sym;
    int opcode;
    int first_word;
    int src_mode = 0, dst_mode = 0;
    char *src, *dst;
    char *comma;
    int value;
    char label[MAX_LABEL + 1];
    int rx, ry;
    char *p1, *p2;
    int src_reg, dst_reg, reg;
    int i;
    
    (void)filename; /* avoid unused parameter warning */
    
    while (fgets(line, MAX_LINE, fp)) {
        line_number++;
        line[strcspn(line, "\n")] = 0;
        
        p = line;
        skip_whitespace(&p);
        
        /* skip empty lines, comments, and labels */
        if (*p == '\0' || *p == ';') continue;
        
        /* skip label if exists */
        if (is_label(p)) {
            while (*p && *p != ':') p++;
            p++;
            skip_whitespace(&p);
        }
        
        /* skip directives except .entry */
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
            continue;
        }
        
        /* handle instructions */
        if (*p) {
            token = p;
            while (*p && !isspace(*p)) p++;
            if (*p) {
                *p = '\0';
                p++;
            }
            
            opcode = get_opcode(token);
            if (opcode >= 0) {
                first_word = 0;
                src_mode = 0;
                dst_mode = 0;
                src = NULL;
                dst = NULL;
                
                /* parse operands */
                skip_whitespace(&p);
                if (*p) {
                    /* remove comments first */
                    char *comment = strchr(p, ';');
                    if (comment) {
                        *comment = '\0';
                    }
                    
                    /* trim trailing spaces after removing comment */
                    while (strlen(p) > 0 && (p[strlen(p)-1] == ' ' || p[strlen(p)-1] == '\t')) {
                        p[strlen(p)-1] = '\0';
                    }
                    
                    /* check if there anything left after removing comment */
                    if (!*p) {
                        /* encode the instruction word */
                        first_word = (opcode << 6) | (src_mode << 4) | (dst_mode << 2) | ABSOLUTE;
                        memory[address++] = first_word;
                        continue;
                    }
                    
                    comma = strchr(p, ',');
                    if (comma) {
                        *comma = '\0';
                        src = p;
                        dst = comma + 1;
                        skip_whitespace(&dst);
                        /* trim spaces from src */
                        while (src[strlen(src)-1] == ' ' || src[strlen(src)-1] == '\t') {
                            src[strlen(src)-1] = '\0';
                        }
                        src_mode = get_addressing_mode(src);
                        dst_mode = get_addressing_mode(dst);
                    } else {
                        /* single operand */
                        dst = p;
                        /* trim spaces */
                        while (*dst && dst[strlen(dst)-1] == ' ') {
                            dst[strlen(dst)-1] = '\0';
                        }
                        dst_mode = get_addressing_mode(dst);
                    }
                }
                
                /* encode first word */
                first_word = (opcode << 6) | (src_mode << 4) | (dst_mode << 2) | ABSOLUTE;
                memory[address++] = first_word;
                
                /* encode additional words */
                if (src) {
                    if (src_mode == IMMEDIATE) {
                        value = parse_number(src + 1); /* skip # */
                        memory[address++] = (value << 2) | ABSOLUTE;
                    }
                    else if (src_mode == DIRECT) {
                        sym = find_symbol(src);
                        if (sym) {
                            if (sym->type == SYMBOL_EXTERNAL) {
                                memory[address] = EXTERNAL;
                                external_refs[ext_ref_count].address = address;
                                strcpy(external_refs[ext_ref_count].name, src);
                                ext_ref_count++;
                            } else {
                                memory[address] = (sym->address << 2) | RELOCATABLE;
                            }
                        } else {
                            print_error("Undefined symbol");
                        }
                        address++;
                    }
                    else if (src_mode == MATRIX) {
                        /* parse matrix: label[rx][ry] */
                        p1 = src;
                        p2 = strchr(p1, '[');
                        strncpy(label, p1, p2 - p1);
                        label[p2 - p1] = '\0';
                        
                        p2++; /* skip [ */
                        rx = get_register_number(p2);
                        p2 = strchr(p2, '[');
                        p2++; /* skip [ */  
                        ry = get_register_number(p2);
                        
                        /* address word */
                        sym = find_symbol(label);
                        if (sym) {
                            if (sym->type == SYMBOL_EXTERNAL) {
                                memory[address] = EXTERNAL;
                                external_refs[ext_ref_count].address = address;
                                strcpy(external_refs[ext_ref_count].name, label);
                                ext_ref_count++;
                            } else {
                                memory[address] = (sym->address << 2) | RELOCATABLE;
                            }
                        } else {
                            print_error("Undefined symbol");
                        }
                        address++;
                        
                        /* index registers word */
                        memory[address++] = (rx << 6) | (ry << 2) | ABSOLUTE;
                    }
                }
                
                if (dst && dst_mode >= 0) {
                    if (dst_mode == IMMEDIATE) {
                        value = parse_number(dst + 1); /* skip # */
                        memory[address++] = (value << 2) | ABSOLUTE;
                    }
                    else if (dst_mode == DIRECT) {
                        sym = find_symbol(dst);
                        if (sym) {
                            if (sym->type == SYMBOL_EXTERNAL) {
                                memory[address] = EXTERNAL;
                                external_refs[ext_ref_count].address = address;
                                strcpy(external_refs[ext_ref_count].name, dst);
                                ext_ref_count++;
                            } else {
                                memory[address] = (sym->address << 2) | RELOCATABLE;
                            }
                        } else {
                            print_error("Undefined symbol");
                        }
                        address++;
                    }
                    else if (dst_mode == MATRIX) {
                        /* label[rx][ry] */
                        p1 = dst;
                        p2 = strchr(p1, '[');
                        strncpy(label, p1, p2 - p1);
                        label[p2 - p1] = '\0';
                        
                        p2++; /* skip [ */
                        rx = get_register_number(p2);
                        p2 = strchr(p2, '[');
                        p2++; /* skip [ */
                        ry = get_register_number(p2);
                        
                        /* address word */
                        sym = find_symbol(label);
                        if (sym) {
                            if (sym->type == SYMBOL_EXTERNAL) {
                                memory[address] = EXTERNAL;
                                external_refs[ext_ref_count].address = address;
                                strcpy(external_refs[ext_ref_count].name, label);
                                ext_ref_count++;
                            } else {
                                memory[address] = (sym->address << 2) | RELOCATABLE;
                            }
                        } else {
                            print_error("Undefined symbol");
                        }
                        address++;
                        
                        /* index registers word */
                        memory[address++] = (rx << 6) | (ry << 2) | ABSOLUTE;
                    }
                    else if (dst_mode == REGISTER && !src) {
                        /* single register operand */
                        reg = get_register_number(dst);
                        memory[address++] = (reg << 2) | ABSOLUTE;
                    }
                }
                
                /* both registers case */
                if (src && dst && src_mode == REGISTER && dst_mode == REGISTER) {
                    src_reg = get_register_number(src);
                    dst_reg = get_register_number(dst);
                    memory[address++] = (src_reg << 6) | (dst_reg << 2) | ABSOLUTE;
                }
            }
        }
    }
    
    /* copy data to memory */
    for (i = 0; i < data_counter; i++) {
        memory[instruction_counter + i] = data_section[i];
    }
    
    return 0;
}