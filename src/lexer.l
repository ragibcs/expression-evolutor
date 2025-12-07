%{
#include "parser.tab.h"
#include "error_handler.h"
#include <string.h>
#include <stdlib.h>

static int found_invalid = 0;
static char invalid_char = 0;

void reset_lexer_state() {
  found_invalid = 0;
  invalid_char = 0;
}

int has_invalid_char() { return found_invalid; }
char get_invalid_char() { return invalid_char; }
%}

%option yylineno

%%

[0-9]+   {  yylval.num=atoi(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]*   {  yylval.id=strdup(yytext); return ID; }
";"      {  return SEMICOLON; }
[ \t\n\r]+   {   }
"//".*   {   }
[+\-*/=()]   {  return yytext[0]; }
.        {  found_invalid = 1; invalid_char = yytext[0]; return yytext[0]; }

%%

int yywrap(){
     return 1;
}
