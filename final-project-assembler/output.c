/* output functions */
#include <stdio.h>
#include "output.h"

/* functions to satisfy linking */
int generate_output_files(char *filename) {
    (void)filename;
    return 0;
}

int count_output_lines(int type) {
    (void)type;
    return 0;
}

void cleanup_partial_output_files(char *filename) {
    (void)filename;
}

FILE *open_output_file(char *filename) {
    (void)filename;
    return NULL;
}

int close_output_file(FILE *file, char *filename) {
    (void)file;
    (void)filename;
    return 0;
}

int process_entry_symbols(FILE *file) {
    (void)file;
    return 0;
}

int process_external_references(FILE *file) {
    (void)file;
    return 0;
}