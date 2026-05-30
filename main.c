#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        printf("\nExample:\n  %s samples/valid_decl.txt\n", argv[0]);
        return 1;
    }

    in_fp = fopen(argv[1], "rb");
    if (in_fp == NULL) {
        fprintf(stderr, "Error: Unable to open file '%s'\n", argv[1]);
        return 1;
    }

    initLexer();        /* skip optional UTF-8 BOM */
    program();          /* start recursive-descent parsing */

    fclose(in_fp);
    return 0;
}
