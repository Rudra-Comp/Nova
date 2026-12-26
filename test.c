#include <stdio.h>
#include <stdlib.h>
#include "Lexer.c"
int main(int argc, char *argv[])
{
	if(argc>=1){
		FILE *file = fopen(argv[1],"r");
		if(file==NULL){
			printf("Error opening file");return 1;
		}
		char* data = read_file_to_string(file);
		fclose(file);
		Token* tok = Lex(data);
		printTokens(tok,data);
		free(tok);
		free(data);
	}
	return 0;
}
