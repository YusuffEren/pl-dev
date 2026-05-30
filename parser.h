#ifndef PARSER_H
#define PARSER_H

/* Recursive-descent parser functions mapping to EBNF rules */
void program();
void decl();
void stmt();
void assign();
void expr();
void term();
void factor();
void if_stmt();
void loop_stmt();
void print_stmt();
void condition();

#endif
