/* assembler */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"
#include "preprocessor.h"
#include "first_pass.h"
#include "second_pass.h"
#include "encoding.h"
#include "utils.h"

/* main assembler function */
int assemble_file(char *filename) {
    FILE *am_file;
    char source_filename[256];
    char am_filename[256];
    char *base_filename;
    int i;
    
    init_assembler();
    
    /* filename comes without extension, add .as */
    sprintf(source_filename, "%s.as", filename);
    base_filename = malloc(strlen(filename) + 1);
    strcpy(base_filename, filename);
    sprintf(am_filename, "%s.am", base_filename);
    
    /* preprocess - handle macros */
    if (preprocess(source_filename, am_filename) != 0) {
        free(base_filename);
        return 1;
    }
    
    /* open preprocessed file */
    am_file = fopen(am_filename, "r");
    if (!am_file) {
        fprintf(stderr, "Error: Cannot open file %s\n", am_filename);
        free(base_filename);
        return 1;
    }
    
    /* first pass */
    if (first_pass(am_file) != 0) {
        fclose(am_file);
        free(base_filename);
        return 1;
    }
    
    /* update data symbol addresses */
    for (i = 0; i < symbol_count; i++) {
        if (symbol_table[i].type == SYMBOL_DATA) {
            symbol_table[i].address += instruction_counter;
        }
    }
    
    /* second pass */
    rewind(am_file);
    line_number = 0;
    if (second_pass(am_file, base_filename) != 0) {
        fclose(am_file);
        free(base_filename);
        return 1;
    }
    
    fclose(am_file);
    
    /* write output files */
    if (!errors_found) {
        write_output_files(base_filename);
    }
    
    free(base_filename);
    return errors_found ? 1 : 0;
}