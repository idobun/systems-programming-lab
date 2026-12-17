/* Maman 14 project - Ido & Ido: 
 * Date: 30.07.2025
 * Students - 
 * Ido Vaknin 
 * Ido Bunker
 * 
 * This project is a two‑pass assembler written in C.
 * It can read assembly files with labels, macros and directives and turn them into machine code.
 * The program is built from small modules that handle preprocessing, building the symbol table, generating code, and writing the output files.
 * 
 * The project work was divided between us in the following way:
 * Ido B worked on the front‑end of the assembler - the preprocessor, first pass, directives parsing, and the symbol table.
 * Ido V worked on the back‑end - the second pass, instruction handling, encoding, output files, and integrating everything in main.c.
 * Both of us shared the utility functions and reviewed each other’s code to make sure it all worked together.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function prototype for the main assembler function */
int assemble_file(char *filename);

/* Function to print a separator line */
void print_separator(void);

/* Function to check if filename is valid */
int is_valid_filename(char *filename);

int main(int argc, char *argv[])
{
    int i;                      /* Loop counter */
    int result;                 /* Result of assembly */
    int any_errors = 0;         /* Flag for any errors */
    int successful_files = 0;   /* Count of successful assemblies */
    int failed_files = 0;       /* Count of failed assemblies */
    
    /* Check if user provided at least one filename */
    if (argc < 2) {
        fprintf(stderr, "Error: No input files specified!\n");
        return 1;
    }
    

    /* Process each file provided on command line */
    for (i = 1; i < argc; i++) {
        /* Check if filename is valid */
        if (!is_valid_filename(argv[i])) {
            fprintf(stderr, "Error: Invalid filename '%s'\n", argv[i]);
            failed_files++;
            any_errors = 1;
            continue;
        }
        
        /* Call assembler for this file */
        result = assemble_file(argv[i]);
        
        /* Check result and update counters */
        if (result != 0) {
            /* Assembly failed */
            fprintf(stderr, "\n Failed! Assembly failed for file: %s\n", argv[i]);
            failed_files++;
            any_errors = 1;
        } else {
            /* Assembly succeeded */
            printf("\n Succses! Assembly completed for file: %s\n", argv[i]);
            successful_files++;
        }
        
        printf("\n");
        print_separator();
    }
    
    
    /* Return exit code */
    if (any_errors) {
        fprintf(stderr, "\nSome files failed to assemble.\n");
        return 1;
    } else {
        printf("\nAll files assembled successfully!\n");
        return 0;
    }
}

/* Print a separator line */
void print_separator(void)
{
    printf("-------------------------------------\n");
}

/*
 * Check if filename is valid
 * Parameter filename - filename to check
 * Returns 1 if valid, 0 if invalid
 */
int is_valid_filename(char *filename)
{
    int length;
    
    /* Check for NULL */
    if (filename == NULL) {
        return 0;
    }
    
    /* Check length */
    length = strlen(filename);
    if (length == 0) {
        return 0;
    }
    
    /* Check for .as extension*/
    if (length > 3) {
        if (strcmp(filename + length - 3, ".as") == 0) {
            fprintf(stderr, "Warning: Filename should not include .as extension\n");
            return 0;
        }
    }
    
    /* All checks passed */
    return 1;
}