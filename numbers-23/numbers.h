
#include <stdio.h>
#include <stdlib.h> /* for exit */

/* A function that gets a number as parameter and prints it into the output file
 * (that is also passed as a parameter) in words */
void print_number(FILE *output_file, int num);

/* A function that prints all the numbers in the input file (using print_number function) */
void print_numbers(FILE *input_file, FILE *output_file);

/* Determines what sent from the command line and initializes the pointers to files accordingly */
void get_files(int argc, char *argv[], FILE **input_file, FILE **output_file);

/* strings that will help to print the numbers: */

char *single_digits[] = {"zero", "one", "two",
                         "three", "four", "five",
                         "six", "seven", "eight", "nine"};

char *two_digits[] = {"ten", "eleven", "twelve",
                      "thirteen", "fourteen",
                      "fifteen", "sixteen",
                      "seventeen", "eighteen", "nineteen"};

/* The first two string are not used, they are making array indexing simple */
char *tens_multiple[] = {"", "", "twenty", "thirty", "forty", "fifty",
                         "sixty", "seventy", "eighty", "ninety"};
