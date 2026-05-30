#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "lexer.h"
#include "symtab.h"

/* ------------------------------------------------------------
   Shared Globals (definitions)
   ------------------------------------------------------------ */
FILE *in_fp;
int   nextToken;
int   charClass;
char  nextChar;
char  lexeme[100];
int   lexLen;
int   lineno = 1;

/* ------------------------------------------------------------
   Helper: Skip UTF-8 BOM (EF BB BF) if present at the top
            of the input file.
   ------------------------------------------------------------ */
static void skipBOM() {
    int c1 = getc(in_fp);
    if (c1 == 0xEF) {
        int c2 = getc(in_fp);
        int c3 = getc(in_fp);
        if (c2 == 0xBB && c3 == 0xBF) {
            return;                 /* BOM consumed, file pointer now
                                        points to first real character */
        }
        /* Not a BOM -- put bytes back (they will be re-read by getChar) */
        if (c3 != EOF) ungetc(c3, in_fp);
        if (c2 != EOF) ungetc(c2, in_fp);
    }
    if (c1 != EOF) ungetc(c1, in_fp);
}

void initLexer() {
    skipBOM();
}

/* ------------------------------------------------------------
   getChar: Read next character from in_fp and classify it.
            Turkish letters (UTF-8 2-byte sequences starting
            with 0xC3, 0xC4 or 0xC5) are treated as LETTER.
   ------------------------------------------------------------ */
void getChar() {
    if ((nextChar = getc(in_fp)) != EOF) {
        unsigned char uc = (unsigned char)nextChar;
        if ((uc >= 'a' && uc <= 'z') ||
            (uc >= 'A' && uc <= 'Z') ||
            uc == 0xC3 || uc == 0xC4 || uc == 0xC5) {
            charClass = LETTER;
        } else if (isdigit(uc)) {
            charClass = DIGIT;
        } else if (uc == ' ' || uc == '\t' || uc == '\n' || uc == '\r') {
            charClass = SPACE;
        } else {
            charClass = UNKNOWN;
        }
    } else {
        charClass = EOF_CLASS;
    }
}

/* ------------------------------------------------------------
   addChar: Append nextChar to the current lexeme.
   ------------------------------------------------------------ */
void addChar() {
    if (lexLen <= 98) {
        lexeme[lexLen++] = nextChar;
        lexeme[lexLen] = '\0';
    } else {
        fprintf(stderr, "Lexical Error at line %d: lexeme too long\n", lineno);
    }
}

/* ------------------------------------------------------------
   getNonBlank: Skip whitespace characters.
   ------------------------------------------------------------ */
void getNonBlank() {
    while (charClass == SPACE) {
        if (nextChar == '\n') lineno++;
        getChar();
    }
}

/* ------------------------------------------------------------
   lookupOp: Determine whether nextChar is a single-character
              operator or the start of a multi-character operator.
   ------------------------------------------------------------ */
static void lookupOp() {
    switch (nextChar) {
        case '(':
            addChar(); nextToken = LEFT_PAREN;  getChar(); break;
        case ')':
            addChar(); nextToken = RIGHT_PAREN; getChar(); break;
        case '{':
            addChar(); nextToken = LEFT_BRACE;  getChar(); break;
        case '}':
            addChar(); nextToken = RIGHT_BRACE; getChar(); break;
        case ';':
            addChar(); nextToken = SEMICOLON;   getChar(); break;
        case ',':
            addChar(); nextToken = COMMA;       getChar(); break;
        case '+':
            addChar(); nextToken = ADD_OP;      getChar(); break;
        case '-':
            addChar(); nextToken = SUB_OP;      getChar(); break;
        case '*':
            addChar(); nextToken = MULT_OP;     getChar(); break;
        case '/':
            addChar(); nextToken = DIV_OP;      getChar(); break;
        case '=':
            addChar();
            getChar();
            if (nextChar == '=') {
                addChar();
                nextToken = EQ_OP;
                getChar();
            } else {
                nextToken = ASSIGN_OP;
            }
            break;
        case '!':
            addChar();
            getChar();
            if (nextChar == '=') {
                addChar();
                nextToken = NE_OP;
                getChar();
            } else {
                nextToken = UNKNOWN;
            }
            break;
        case '<':
            addChar();
            getChar();
            if (nextChar == '=') {
                addChar();
                nextToken = LE_OP;
                getChar();
            } else {
                nextToken = LT_OP;
            }
            break;
        case '>':
            addChar();
            getChar();
            if (nextChar == '=') {
                addChar();
                nextToken = GE_OP;
                getChar();
            } else {
                nextToken = GT_OP;
            }
            break;
        default:
            addChar();
            nextToken = UNKNOWN;
            getChar();
            break;
    }
}

/* ------------------------------------------------------------
   lex(): The principal lexical analysis function.
   Returns the next token code and stores metadata in globals.
   ------------------------------------------------------------ */
int lex() {
    lexLen = 0;
    lexeme[0] = '\0';
    getNonBlank();

    switch (charClass) {
        /* ------------------------------------------------
           Identifier (or keyword)
           ------------------------------------------------ */
        case LETTER:
            addChar();
            /* Turkish chars are 2-byte UTF-8. If we just read
               the lead byte (0xC3 / 0xC4 / 0xC5), consume the
               trailing continuation byte immediately. */
            if ((unsigned char)nextChar == 0xC3 ||
                (unsigned char)nextChar == 0xC4 ||
                (unsigned char)nextChar == 0xC5) {
                getChar();
                addChar();
            }
            getChar();
            while (charClass == LETTER || charClass == DIGIT) {
                addChar();
                if ((unsigned char)nextChar == 0xC3 ||
                    (unsigned char)nextChar == 0xC4 ||
                    (unsigned char)nextChar == 0xC5) {
                    getChar();
                    addChar();
                }
                getChar();
            }
            {
                int kw = lookup(lexeme);
                if (kw != -1)
                    nextToken = kw;
                else
                    nextToken = IDENT;
            }
            break;

        /* ------------------------------------------------
           Integer literal
           ------------------------------------------------ */
        case DIGIT:
            addChar();
            getChar();
            while (charClass == DIGIT) {
                addChar();
                getChar();
            }
            nextToken = INT_LIT;
            break;

        /* ------------------------------------------------
           Operators and punctuation
           ------------------------------------------------ */
        case UNKNOWN:
            lookupOp();
            break;

        /* ------------------------------------------------
           End of file
           ------------------------------------------------ */
        case EOF_CLASS:
            nextToken = EOF_TOKEN;
            strcpy(lexeme, "EOF");
            break;
    }

    printf("Token: %-12s  Lexeme: %s\n", tokenToString(nextToken), lexeme);
    return nextToken;
}

/* ------------------------------------------------------------
   tokenToString: Pretty-print a token code.
   ------------------------------------------------------------ */
const char* tokenToString(int token) {
    switch (token) {
        case INT_LIT:     return "INT_LIT";
        case IDENT:       return "IDENT";
        case ASSIGN_OP:   return "ASSIGN_OP";
        case ADD_OP:      return "ADD_OP";
        case SUB_OP:      return "SUB_OP";
        case MULT_OP:     return "MULT_OP";
        case DIV_OP:      return "DIV_OP";
        case LEFT_PAREN:  return "LEFT_PAREN";
        case RIGHT_PAREN: return "RIGHT_PAREN";
        case LEFT_BRACE:  return "LEFT_BRACE";
        case RIGHT_BRACE: return "RIGHT_BRACE";
        case SEMICOLON:   return "SEMICOLON";
        case COMMA:       return "COMMA";
        case EQ_OP:       return "EQ_OP";
        case NE_OP:       return "NE_OP";
        case LT_OP:       return "LT_OP";
        case GT_OP:       return "GT_OP";
        case LE_OP:       return "LE_OP";
        case GE_OP:       return "GE_OP";
        case DEGISKEN:    return "DEGISKEN(de\xC4\x9F" "i\xC5\x9F" "ken)";
        case EGER:        return "EGER(e\xC4\x9F" "er)";
        case DEGILSE:     return "DEGILSE(de\xC4\x9F" "ilse)";
        case DONGU:       return "DONGU(d\xC3\xB6" "ng\xC3\xBC)";
        case YAZDIR:      return "YAZDIR(yazd\xC4\xB1" "r)";
        case EOF_TOKEN:   return "EOF";
        default:          return "UNKNOWN";
    }
}
