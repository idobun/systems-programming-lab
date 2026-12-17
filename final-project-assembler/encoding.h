/* base-4 encoding function declarations */

#ifndef ENCODING_H
#define ENCODING_H

/* encode value to base 4 representation
 * value - Value to encode
 * output - output buffer for base 4 string
 */
void encode_to_base4(int value, char *output);

/* Encode word to base-4
 * word value to encode
 * base4_string - Output buffer for base 4 string
 * Returns - 0 on success, non-zero on error
 */
int encode_word_to_base4(int word_value, char *base4_string);

/* Write all output files */
void write_output_files(char *base_filename);

/* Generate all output files
 * base_filename - Base filename
 * Returns - 0 on success, non-zero on error
 */
int generate_output_files(char *base_filename);

#endif /* ENCODING_H */