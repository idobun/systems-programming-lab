
/* Program that receives as command line arguments names of input and output
 * files and prints the names of the numbers in the input file to the output file
 * author: Elad Shoshani */

#include "numbers.h"

/* The main method */
int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    
    /* initializing the File pointers */
    get_files(argc, argv, &input_file, &output_file);
    
    /* printing the numbers from the input file */
    print_numbers(input_file, output_file);
    
    /* closing the files */
    fclose(input_file);
    fclose(output_file);
    
    return 0;
}

void get_files(int argc, char *argv[], FILE **input_file, FILE **output_file) {
    switch (argc) {
        case 1: /* no file names */
            *input_file = stdin;
            *output_file = stdout;
            /* the user need to enter the numbers himself: */
            printf("please enter the numbers:\n");
            break;
        case 2: /* only input file name (one command line argument) */
            if (!(*input_file = fopen(argv[1], "r"))) { /* check for problem */
                fprintf(stderr, "cannot open input file\n");
                exit(0);
            }
            *output_file = stdout;
            break;
        case 3: /* both file names are in the command line (two command line arguments) */
            if (!(*input_file = fopen(argv[1], "r"))) { /* check for problems */
                fprintf(stderr, "cannot open input file\n");
                exit(0);
            }
            if (!(*output_file = fopen(argv[2], "w"))) { /* check for problems */
                fprintf(stderr, "cannot open output file\n");
                exit(0);
            }
            break;
        default: /* problem - more than 2 arguments in the command line */
            fprintf(stderr, "Too many arguments supplied.\n");
            exit(0);
    }
}

void print_numbers(FILE *input_file, FILE *output_file) {
    int num;
    while (fscanf(input_file, "%d", &num) != EOF) {
        print_number(output_file, num);
    }
}

void print_number(FILE *output_file, int num) {
    int right_digit = num / 10;
    int left_digit = num % 10;
    
    /* numbers with "special names" */
    if (num >= 10 && num <= 19) {
        fprintf(output_file, "%s\n", two_digits[left_digit]);
        return;
    }
    
    if (num < 10) { /* one digit number */
        fprintf(output_file, "%s\n", single_digits[left_digit]);
        return;
    }
    
    /* the number is bigger or equals to 20 */
    fprintf(output_file, "%s", tens_multiple[right_digit]);
    
    if (left_digit) /* Does not divide by 10 */
        fprintf(output_file, " %s\n", single_digits[left_digit]);
    else
        fprintf(output_file, "\n");
    
}

