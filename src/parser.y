%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"
#include "error_handler.h"
void yyerror(const char *s);
int yylex(void);
extern int yylineno;
extern char* yytext;
extern int has_invalid_char();
extern char get_invalid_char();
extern void reset_lexer_state();
static int total_stmt = 0;
static char stmt_text[256];
void reset_parser() { total_stmt = 0; reset_lexer_state(); }
int get_total_stmt() { return total_stmt; }
%}

%union{
    int num;
    char *id;
    char *tmp;
}

%token <num> NUMBER
%token <id> ID
%token SEMICOLON
%left '+'  '-'
%left '*'  '/'
%type <tmp> expr term factor

%%

prog: prog stmt | stmt;

stmt:
  ID '=' expr SEMICOLON {
    total_stmt++;
    snprintf(stmt_text, 256, "%s = ... ;", $1);
    set_curr_stmt(stmt_text);
    set_stmt_num(total_stmt);
    assign($1,$3);
    emit_block_sep();
    reset_tmp();
    free($1);
    free($3);
  }
  | expr SEMICOLON {
    total_stmt++;
    set_curr_stmt("(expression);");
    set_stmt_num(total_stmt);
    emit_block_sep();
    reset_tmp();
    free($1);
  }
  | error SEMICOLON {
    total_stmt++;
    set_err_num(total_stmt);
    if (has_invalid_char()) {
      char msg[100];
      snprintf(msg, 100, "Invalid character '%c'", get_invalid_char());
      err2(msg, "Use only letters, digits, underscore for names", yylineno);
      reset_lexer_state();
    } else {
      err("Syntax error - check for missing operands or operators", yylineno);
    }
    reset_tmp();
    yyerrok;
  }
  ;

expr:
  expr '+' term {$$=mktmp();add($$,$1,$3);free($1);free($3);}
  |expr '-' term {$$=mktmp();sub($$,$1,$3);free($1);free($3);}
  |term {$$=$1;}
  ;

term:
  term '*' factor {$$=mktmp();mul($$,$1,$3);free($1);free($3);}
  |term '/' factor {$$=mktmp();divi($$,$1,$3);free($1);free($3);}
  |factor {$$=$1;}
  ;

factor:
  NUMBER {char buf[32];snprintf(buf,32,"%d",$1);$$=strdup(buf);}
  |ID {$$=$1;}
  |'(' expr ')' {$$=$2;}
  ;

%%

void yyerror(const char *s){}
