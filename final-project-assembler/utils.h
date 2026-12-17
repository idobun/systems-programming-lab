/* Utility functions */
#ifndef UTILS_H
#define UTILS_H

void skip_whitespace(char **p);
char *get_base_filename(char *filename);
int is_label(char *str);
int is_register(char *str);
int get_register_number(char *str);
int parse_number(char *str);
void init_assembler(void);
void print_error(char *msg);

#endif /* UTILS_H */