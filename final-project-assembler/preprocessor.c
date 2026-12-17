/* Macros preprocessing  */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "preprocessor.h"
#include "utils.h"

/* preprocessor for macros */
int preprocess(char *filename, char *am_filename) {
    FILE *input, *output;
    char line[MAX_LINE + 1];
    char *p;
    int in_macro = 0;
    int current_macro = -1;
    int found_macro;
    int i, j;
    
    input = fopen(filename, "r");
    if (!input) {
        fprintf(stderr, "Error: Cannot open input file %s\n", filename);
        return 1;
    }
    
    output = fopen(am_filename, "w");
    if (!output) {
        fprintf(stderr, "Error: Cannot create output file %s\n", am_filename);
        fclose(input);
        return 1;
    }
    
    while (fgets(line, MAX_LINE, input)) {
        /* remove newline */
        line[strcspn(line, "\n")] = 0;
        
        p = line;
        skip_whitespace(&p);
        
        /* check for macro start */
        if (strncmp(p, "mcro ", 5) == 0) {
            p += 5;
            skip_whitespace(&p);
            current_macro = macro_count++;
            strcpy(macros[current_macro].name, p);
            macros[current_macro].line_count = 0;
            in_macro = 1;
            continue;
        }
        
        /* check for macro end */
        if (strcmp(p, "mcroend") == 0) {
            in_macro = 0;
            continue;
        }
        
        /* if in macro, store line */
        if (in_macro) {
            strcpy(macros[current_macro].lines[macros[current_macro].line_count++], line);
            continue;
        }
        
        /* check if line is a macro call */
        found_macro = 0;
        for (i = 0; i < macro_count; i++) {
            /* check if line starts with macro name */
            if (strncmp(p, macros[i].name, strlen(macros[i].name)) == 0) {
                char *after = p + strlen(macros[i].name);
                /* make sure it's not part of a longer word */
                if (*after == '\0' || isspace(*after) || *after == ';') {
                    /* expand macro */
                    for (j = 0; j < macros[i].line_count; j++) {
                        fprintf(output, "%s\n", macros[i].lines[j]);
                    }
                    found_macro = 1;
                    break;
                }
            }
        }
        
        if (!found_macro) {
            fprintf(output, "%s\n", line);
        }
    }
    
    fclose(input);
    fclose(output);
    return 0;
}