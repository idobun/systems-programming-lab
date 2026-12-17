/* instructions processing function declarations */

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

/*
 * Get opcode from mnemonic
 * Parameters - mnemonic - instruction mnemonic string
 * Returns - Opcode number 0-15, or -1 if not found
 */
int get_opcode(char *mnemonic);

/*
 * Get opcode number from mnemonic 
 * Parameters- mnemonic - instruction mnemonic string
 * Returns opcode number 0-15, or -1 if not found
 */
int get_opcode_number(char *mnemonic);

/*
 * get instruction name from opcode
 * Parameters opcode - Opcode number 0-15
 * Returns instruction name string, or NULL if invalid
 */
char *get_instruction_name(int opcode);

/*
 * get addressing mode of operand
 * Parameters - operand - operand string
 * Returns addressing mode (IMMEDIATE, DIRECT, MATRIX, REGISTER)
 */
int get_addressing_mode(char *operand);

/*
 * parse addressing mode
 * Parameters - operand - operand string
 * Returns addressing mode (IMMEDIATE, DIRECT, MATRIX, REGISTER)
 */
int parse_addressing_mode(char *operand);

/*
 * Validate addressing mode for instruction
 * Parameters - 
 *  mode - addressing mode
 *  opcode - instruction opcode
 *  is_source - 1 if source operand, 0 if destination
 * Returns 1 if valid, 0 if invalid
 */
int validate_addressing_mode(int mode, int opcode, int is_source);

/*
 * Validate operand count for instruction
 * Parameters -
 *  opcode - Instruction opcode
 *  operand_count - Number of operands
 * Returns 1 if valid, 0 if invalid
 */
int validate_operand_count(int opcode, int operand_count);

/*
 * Get expected operand count for instruction
 * Parameters opcode - Instruction opcode
 * Returns expected operand count 0, 1, or 2
 */
int get_expected_operand_count(int opcode);

/*
 * Encode combined register word
 * Parameters-
 *  source_reg - Source register operand
 *  dest_reg - Destination register operand
 * Returns encoded combined register word
 */
int encode_combined_register_word(char *source_reg, char *dest_reg);

/*
 * get register number from operand
 * Parameter operand - Register operand string
 * Returns register number 0-7, or -1 if invalid
 */
int get_register_number_from_operand(char *operand);

/*
 * check if instruction is valid
 * Parameter mnemonic - Instruction mnemonic
 * Returns 1 if valid, 0 if invalid
 */
int is_valid_instruction(char *mnemonic);

/*
 * Check if word is reserved instruction
 * Parameter word - Word to check
 * Returns 1 if reserved, 0 if not
 */
int is_reserved_word(char *word);

/*
 * Check if word is register name
 * Parameter word - Word to check
 * Returns 1 if register name, 0 if not
 */
int is_register_name(char *word);

#endif /* INSTRUCTIONS_H */