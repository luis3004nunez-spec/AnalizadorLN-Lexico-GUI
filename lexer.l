%{
#include <windows.h>
#include <stdio.h>
#include <string.h>

HWND hOutput;

void setOutputHWND(HWND hwnd) { hOutput = hwnd; }

void print_token_gui(int token, char* lexeme) {
    static char buffer[10000] = "";
    char line[128];
    sprintf(line, "<%d, %s>\r\n", token, lexeme);
    strcat(buffer, line);
    SetWindowText(hOutput, buffer);
}

#define IF 1
#define THEN 2
#define ELSE 3
#define ID 4
#define NUM 5
#define PLUS 6
#define MINUS 7
#define MUL 8
#define DIV 9
#define EQ 10
#define LPAREN 11
#define RPAREN 12
#define LEX_ERROR 99

%}

%%

[ \t\n]+          ;
if                { print_token_gui(IF, yytext); }
then              { print_token_gui(THEN, yytext); }
else              { print_token_gui(ELSE, yytext); }
[a-zA-Z_][a-zA-Z0-9_]*  { print_token_gui(ID, yytext); }
[0-9]+            { print_token_gui(NUM, yytext); }
"+"               { print_token_gui(PLUS, yytext); }
"-"               { print_token_gui(MINUS, yytext); }
"*"               { print_token_gui(MUL, yytext); }
"/"               { print_token_gui(DIV, yytext); }
"="               { print_token_gui(EQ, yytext); }
"("               { print_token_gui(LPAREN, yytext); }
")"               { print_token_gui(RPAREN, yytext); }
.                 { print_token_gui(ERROR, yytext); }
.  { print_token_gui(LEX_ERROR, yytext); return LEX_ERROR; }

%%

int yywrap() { return 1; }
