#ifndef Lexer_H
#define Lexer_H
typedef enum{
	NAME,INTEGER,FLOAT,LPAR,RPAR,U_OP,B_OP,ASSIGN,INDENT,DEDENT,NL,END_TOK
} TokenType;
typedef struct{
	TokenType type;
	int index, length, line, col;
} Token;
char* read_file_to_string(FILE *file);
Token* Lex(const char*);
void printTokens(Token*,const char*);
void freeTokens(Token*);
#endif