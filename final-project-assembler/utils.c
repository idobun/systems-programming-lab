/* Utility functions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "utils.h"

/* skipping whitespaces */
void skip_whitespace(char **p) {
    while (**p && isspace(**p)) (*p)++;
}

char *get_base_filename(char *filename) {
    char *base = malloc(strlen(filename) + 1);
    char *dot;
    strcpy(base, filename);
    dot = strrchr(base, '.');
    if (dot && strcmp(dot, ".as") == 0) {
        *dot = '\0';
    }
    return base;
}

int is_label(char *str) {
    char *p = str;
    while (*p && *p != ':' && !isspace(*p)) p++;
    return (*p == ':');
}

int is_register(char *str) {
    return (str[0] == 'r' && str[1] >= '0' && str[1] <= '7' && str[2] == '\0');
}

int get_register_number(char *str) {
    if (is_register(str)) {
        return str[1] - '0';
    }
    return -1;
}

int parse_number(char *str) {
    return atoi(str);
}

/* initializes the assemblers state */
void init_assembler(void) {
    instruction_counter = CODE_START;
    data_counter = 0;
    line_number = 0;
    errors_found = 0;
    symbol_count = 0;
    ext_ref_count = 0;
    macro_count = 0;
    memset(memory, 0, sizeof(memory));
    memset(data_section, 0, sizeof(data_section));
}

/* error printing */
void print_error(char *msg) {
    fprintf(stderr, "Error in line %d: %s\n", line_number, msg);
    errors_found = 1;
}