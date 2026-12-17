/* directives.h - Directive processing function declarations */

#ifndef DIRECTIVES_H
#define DIRECTIVES_H

/* Directive procecing functions*/

void process_string_directive(char *operand);

void process_data_directive(char *operand);

void process_mat_directive(char *label, char *operand);

/* word counting functions, returns number of words needed, or -1 on error */

int count_data_directive_words(char *operands);

int count_string_directive_words(char *operands);

int count_mat_directive_words(char *operands);

/* directives encoding functions, returns 0 on success, non-zero on error */
int encode_data_directive(char *operands, int start_address);

int encode_string_directive(char *operands, int start_address);

int encode_mat_directive(char *operands, int start_address);

/* Symbol manegment functions, Returns 0 on success, non-zero on error */
int mark_symbol_as_entry(char *symbol_name);

int add_external_symbol(char *symbol_name);

#endif /* DIRECTIVES_H */