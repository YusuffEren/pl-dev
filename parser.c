#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "symtab.h"
#include "parser.h"

/* ------------------------------------------------------------
   error(): Print a friendly syntax error and halt.
   ------------------------------------------------------------ */
static void error(const char *msg) {
    printf("\n>>> SOZDIZIMI HATASI (Syntax Error) satir %d <<<\n", lineno);
    printf("    %s\n", msg);
    printf("    Mevcut lexeme: '%s' (%s)\n",
           lexeme, tokenToString(nextToken));
    exit(1);
}

/* ------------------------------------------------------------
   match(): Verify that the current token is what we expect;
             if so, advance to the next token via lex().
   ------------------------------------------------------------ */
static void match(int expected) {
    if (nextToken == expected) {
        lex();
    } else {
        printf("\n>>> SOZDIZIMI HATASI (Syntax Error) satir %d <<<\n", lineno);
        printf("    Beklenen: %s\n", tokenToString(expected));
        printf("    Bulunan:  '%s' (%s)\n",
               lexeme, tokenToString(nextToken));
        exit(1);
    }
}

/* ============================================================
   EBNF Rule: program -> { declaration | statement }
   ============================================================ */
void program() {
    getChar();          /* textbook-style initialisation */
    lex();              /* load first token into nextToken */
    while (nextToken != EOF_TOKEN) {
        if (nextToken == DEGISKEN)
            decl();
        else
            stmt();
    }
    printf("\n=== Ayristirma basariyla tamamlandi. ===\n");
    printf("    Sozcuksel veya sozdizimi hatasi bulunamadi.\n");

    /* Print the symbol table at the end */
    printSymbolTable();
}

/* ============================================================
   EBNF Rule: decl -> 'değişken' ident { ',' ident } ';'
   ============================================================ */
void decl() {
    match(DEGISKEN);
    /* Save the identifier name before match consumes it */
    {
        char saved[100];
        strncpy(saved, lexeme, 99);
        saved[99] = '\0';
        match(IDENT);
        addSymbol(saved, IDENT);
    }
    while (nextToken == COMMA) {
        lex();
        {
            char saved[100];
            strncpy(saved, lexeme, 99);
            saved[99] = '\0';
            match(IDENT);
            addSymbol(saved, IDENT);
        }
    }
    match(SEMICOLON);
}

/* ============================================================
   EBNF Rule: stmt -> assign | if_stmt | loop_stmt | print_stmt
   ============================================================ */
void stmt() {
    switch (nextToken) {
        case IDENT:   assign();     break;
        case EGER:    if_stmt();    break;
        case DONGU:   loop_stmt();  break;
        case YAZDIR:  print_stmt(); break;
        default:
            error("Beklenmeyen deyim baslangi\xC3\xA7i");
    }
}

/* ============================================================
   EBNF Rule: assign -> ident '=' expr ';'
   ============================================================ */
void assign() {
    match(IDENT);
    match(ASSIGN_OP);
    expr();
    match(SEMICOLON);
}

/* ============================================================
   EBNF Rule: expr -> term { ('+'|'-') term }
   ============================================================ */
void expr() {
    term();
    while (nextToken == ADD_OP || nextToken == SUB_OP) {
        lex();
        term();
    }
}

/* ============================================================
   EBNF Rule: term -> factor { ('*'|'/') factor }
   ============================================================ */
void term() {
    factor();
    while (nextToken == MULT_OP || nextToken == DIV_OP) {
        lex();
        factor();
    }
}

/* ============================================================
   EBNF Rule: factor -> ident | int_lit | '(' expr ')'
   ============================================================ */
void factor() {
    if (nextToken == IDENT || nextToken == INT_LIT) {
        lex();
    } else if (nextToken == LEFT_PAREN) {
        lex();
        expr();
        match(RIGHT_PAREN);
    } else {
        error("Tanimlayici, tamsayi veya '(' bekleniyor");
    }
}

/* ============================================================
   EBNF Rule: if_stmt -> 'eğer' '(' condition ')' '{' { stmt } '}'
                         [ 'değilse' '{' { stmt } '}' ]
   ============================================================ */
void if_stmt() {
    match(EGER);
    match(LEFT_PAREN);
    condition();
    match(RIGHT_PAREN);
    match(LEFT_BRACE);
    while (nextToken != RIGHT_BRACE && nextToken != EOF_TOKEN) {
        stmt();
    }
    match(RIGHT_BRACE);
    if (nextToken == DEGILSE) {
        lex();
        match(LEFT_BRACE);
        while (nextToken != RIGHT_BRACE && nextToken != EOF_TOKEN) {
            stmt();
        }
        match(RIGHT_BRACE);
    }
}

/* ============================================================
   EBNF Rule: loop_stmt -> 'döngü' '(' condition ')' '{' { stmt } '}'
   ============================================================ */
void loop_stmt() {
    match(DONGU);
    match(LEFT_PAREN);
    condition();
    match(RIGHT_PAREN);
    match(LEFT_BRACE);
    while (nextToken != RIGHT_BRACE && nextToken != EOF_TOKEN) {
        stmt();
    }
    match(RIGHT_BRACE);
}

/* ============================================================
   EBNF Rule: print_stmt -> 'yazdır' '(' expr ')' ';'
   ============================================================ */
void print_stmt() {
    match(YAZDIR);
    match(LEFT_PAREN);
    expr();
    match(RIGHT_PAREN);
    match(SEMICOLON);
}

/* ============================================================
   EBNF Rule: condition -> expr rel_op expr
   rel_op -> '==' | '!=' | '<' | '>' | '<=' | '>='
   ============================================================ */
void condition() {
    expr();
    if (nextToken == EQ_OP || nextToken == NE_OP ||
        nextToken == LT_OP || nextToken == GT_OP ||
        nextToken == LE_OP || nextToken == GE_OP) {
        lex();
        expr();
    } else {
        error("Iliskisel operator bekleniyor (==, !=, <, >, <=, >=)");
    }
}
