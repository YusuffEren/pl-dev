#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "symtab.h"
#include "lexer.h"

/* ------------------------------------------------------------
   Static keyword table (Symbol Table – Keywords Section)
   These Turkish-inspired keywords are distinguished from
   user-defined identifiers at lexical-analysis time.
   The strings use UTF-8 encoding for Turkish characters.
   ------------------------------------------------------------ */
static Symbol keywords[] = {
    {"\x64\x65\xC4\x9F\x69\xC5\x9F\x6B\x65\x6E", DEGISKEN},   /* değişken */
    {"\x65\xC4\x9F\x65\x72",                       EGER},       /* eğer     */
    {"\x64\x65\xC4\x9F\x69\x6C\x73\x65",           DEGILSE},    /* değilse  */
    {"\x64\xC3\xB6\x6E\x67\xC3\xBC",               DONGU},      /* döngü    */
    {"\x79\x61\x7A\x64\xC4\xB1\x72",               YAZDIR},     /* yazdır   */
    {NULL, 0}
};

/* ------------------------------------------------------------
   Dynamic identifier table (Symbol Table – Identifiers Section)
   Declared variables are added here by the parser during
   'değişken' declarations.
   ------------------------------------------------------------ */
#define MAX_IDENTS 256

static Symbol identifiers[MAX_IDENTS];
static int    identCount = 0;

/* ------------------------------------------------------------
   lookup: Search the keyword table.
   Returns the token code if found, otherwise -1.
   ------------------------------------------------------------ */
int lookup(char *s) {
    int i = 0;
    while (keywords[i].name != NULL) {
        if (strcmp(keywords[i].name, s) == 0)
            return keywords[i].token;
        i++;
    }
    return -1;
}

/* ------------------------------------------------------------
   addSymbol: Add a user-declared identifier to the table.
   Returns 1 if successfully added, 0 if already exists.
   ------------------------------------------------------------ */
int addSymbol(const char *name, int token) {
    int i;
    /* Check if already declared */
    for (i = 0; i < identCount; i++) {
        if (strcmp(identifiers[i].name, name) == 0) {
            return 0;  /* already exists */
        }
    }
    if (identCount >= MAX_IDENTS) {
        fprintf(stderr, "Symbol table full!\n");
        return 0;
    }
    identifiers[identCount].name = strdup(name);
    identifiers[identCount].token = token;
    identCount++;
    return 1;
}

/* ------------------------------------------------------------
   printSymbolTable: Display the full symbol table.
   Shows keywords (built-in) and user-declared identifiers.
   ------------------------------------------------------------ */
void printSymbolTable(void) {
    int i;
    printf("\n========================================\n");
    printf("         SEMBOL TABLOSU (Symbol Table)\n");
    printf("========================================\n");
    printf("  %-20s  %-12s  %s\n", "Isim", "Token Kodu", "Tur");
    printf("  %-20s  %-12s  %s\n", "----", "----------", "---");

    /* Print keywords */
    i = 0;
    while (keywords[i].name != NULL) {
        printf("  %-20s  %-12s  %s\n",
               keywords[i].name,
               tokenToString(keywords[i].token),
               "Anahtar Kelime");
        i++;
    }

    /* Print user-declared identifiers */
    for (i = 0; i < identCount; i++) {
        printf("  %-20s  %-12s  %s\n",
               identifiers[i].name,
               tokenToString(identifiers[i].token),
               "Tanimlayici");
    }

    printf("========================================\n");
    printf("  Toplam: %d anahtar kelime, %d tanimlayici\n",
           5, identCount);
    printf("========================================\n");
}
