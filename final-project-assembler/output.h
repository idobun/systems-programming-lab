/* Output generation function declarations */
#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>

int generate_output_files(char *filename);
int count_output_lines(int type);
void cleanup_partial_output_files(char *filename);
FILE *open_output_file(char *filename);
int close_output_file(FILE *file, char *filename);
int process_entry_symbols(FILE *file);
int process_external_references(FILE *file);

#endif /* OUTPUT_H */