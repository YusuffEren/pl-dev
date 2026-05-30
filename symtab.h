#ifndef SYMTAB_H
#define SYMTAB_H

typedef struct {
    char *name;
    int  token;
} Symbol;

/* Look up a string in the keyword table.
   Returns the corresponding token code, or -1 if not found. */
int lookup(char *s);

/* Add a user-declared identifier to the symbol table.
   Returns 1 if added successfully, 0 if already exists. */
int addSymbol(const char *name, int token);

/* Print the entire symbol table (keywords + identifiers). */
void printSymbolTable(void);

#endif
