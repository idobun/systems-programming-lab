/* encoding and output*/
#include <stdio.h>
#include "assembler.h"
#include "encoding.h"

/* base4 encoding */
void encode_to_base4(int value, char *output) {
    int i;
    int digit;
    value &= 0x3FF; /* mask to 10 bits */
    
    for (i = 4; i >= 0; i--) {
        digit = (value >> (i * 2)) & 0x3;
        output[4 - i] = 'a' + digit;
    }
    output[5] = '\0';
}

/* write output files */
void write_output_files(char *base_filename) {
    FILE *fp;
    char filename[256];
    char encoded[6];
    int i;
    int has_entries;
    
    /* write .ob file */
    sprintf(filename, "%s.ob", base_filename);
    fp = fopen(filename, "w");
    if (fp) {
        /* instruction count and data count in base-4 */
        encode_to_base4(instruction_counter - CODE_START, encoded);
        fprintf(fp, "  %s ", encoded + 2); /* skip leading zeros */
        encode_to_base4(data_counter, encoded);
        fprintf(fp, "\t%s\n", encoded + 3); /* skip leading zeros */
        
        /* code and data */
        for (i = CODE_START; i < instruction_counter + data_counter; i++) {
            encode_to_base4(i, encoded);
            fprintf(fp, "%s ", encoded + 1); /* skip first zero */
            encode_to_base4(memory[i], encoded);
            fprintf(fp, "\t%s\n", encoded);
        }
        fclose(fp);
    }
    
    /* write .ent file if there are entries */
    has_entries = 0;
    for (i = 0; i < symbol_count; i++) {
        if (symbol_table[i].is_entry) {
            has_entries = 1;
            break;
        }
    }
    
    if (has_entries) {
        sprintf(filename, "%s.ent", base_filename);
        fp = fopen(filename, "w");
        if (fp) {
            for (i = 0; i < symbol_count; i++) {
                if (symbol_table[i].is_entry) {
                    encode_to_base4(symbol_table[i].address, encoded);
                    fprintf(fp, "%s %s\n", symbol_table[i].name, encoded + 1);
                }
            }
            fclose(fp);
        }
    }
    
    /* write .ext file if there are external references */
    if (ext_ref_count > 0) {
        sprintf(filename, "%s.ext", base_filename);
        fp = fopen(filename, "w");
        if (fp) {
            for (i = 0; i < ext_ref_count; i++) {
                encode_to_base4(external_refs[i].address, encoded);
                fprintf(fp, "%s %s\n", external_refs[i].name, encoded + 1);
            }
            fclose(fp);
        }
    }
}