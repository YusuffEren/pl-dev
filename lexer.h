#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

/* ============================================================
   Token Codes
   ============================================================ */
#define INT_LIT     10
#define IDENT       11

#define ASSIGN_OP   20
#define ADD_OP      21
#define SUB_OP      22
#define MULT_OP     23
#define DIV_OP      24
#define LEFT_PAREN  25
#define RIGHT_PAREN 26
#define LEFT_BRACE  27
#define RIGHT_BRACE 28
#define SEMICOLON   29
#define COMMA       30
#define EQ_OP       31
#define NE_OP       32
#define LT_OP       33
#define GT_OP       34
#define LE_OP       35
#define GE_OP       36

#define EOF_TOKEN   98

/* Keyword tokens */
#define DEGISKEN    40
#define EGER        41
#define DEGILSE     42
#define DONGU       43
#define YAZDIR      44

/* ============================================================
   Character Classes
   ============================================================ */
#define LETTER      0
#define DIGIT       1
#define SPACE       2
#define UNKNOWN     99
#define EOF_CLASS   100

/* ============================================================
   Shared Globals
   ============================================================ */
extern FILE *in_fp;
extern int   nextToken;
extern int   charClass;
extern char  nextChar;
extern char  lexeme[100];
extern int   lexLen;
extern int   lineno;

/* ============================================================
   Function Prototypes
   ============================================================ */
void initLexer();
void getChar();
void addChar();
void getNonBlank();
int  lex();
const char* tokenToString(int token);

#endif
