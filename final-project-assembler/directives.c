/* Directive processing */
#include <string.h>
#include "assembler.h"
#include "directives.h"
#include "utils.h"

void process_string_directive(char *operand) {
    if (*operand != '"') {
        print_error("String must start with quote");
        return;
    }
    operand++; /* skip opening quote */
    while (*operand && *operand != '"') {
        data_section[data_counter++] = *operand;
        operand++;
    }
    if (*operand != '"') {
        print_error("String not closed");
        return;
    }
    data_section[data_counter++] = 0; /* null terminator */
}

void process_data_directive(char *operand) {
    char *token = strtok(operand, ",");
    while (token) {
        skip_whitespace(&token);
        /* simple check if it's a number */
        if (!(*token == '-' || *token == '+' || (*token >= '0' && *token <= '9'))) {
            print_error("Invalid number in .data");
            return;
        }
        data_section[data_counter++] = parse_number(token);
        token = strtok(NULL, ",");
    }
}

void process_mat_directive(char *label, char *operand) {
    /* parse [rows][cols] values... */
    char *p;
    char *token;
    
    /* Avoid unused parameter warning */
    (void)label;
    
    p = operand;
    
    /* skip [rows][cols]  */
    while (*p && *p != ']') p++;
    if (*p) p++; /* skip ] */
    while (*p && *p != ']') p++;
    if (*p) p++; /* skip ] */
    
    skip_whitespace(&p);
    
    /* parse values if provided, otherwise fill with zeros */
    if (*p) {
        token = strtok(p, ",");
        while (token) {
            skip_whitespace(&token);
            data_section[data_counter++] = parse_number(token);
            token = strtok(NULL, ",");
        }
    } else {
        /* No values provided, allocate space filled with zeros */
        int size = 25; 
        int i;
        for (i = 0; i < size; i++) {
            data_section[data_counter++] = 0;
        }
    }
}