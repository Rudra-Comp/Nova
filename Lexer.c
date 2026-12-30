#include "Lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
char* read_file_to_string(FILE *file){
	char *result, buffer[256];
	size_t stored=0, capacity = 512;
	result = (char*)malloc(capacity*sizeof(char));
	if(result==NULL) return NULL;
	size_t bytes_read;
	while(fgets(buffer,sizeof(buffer),file)!=NULL){
		bytes_read = strlen(buffer);
		if((stored+bytes_read+1)>capacity){
			while(stored+bytes_read+1>capacity){
				capacity = capacity * 2;
			}
			char *temp = realloc(result,capacity*sizeof(char));
			if(temp == NULL){
				free(result);
				return NULL;
			}
			result = temp;
		}
		memcpy(result+stored,buffer,bytes_read);
		stored = stored + bytes_read;
	}
	if(ferror(file)){
		free(result);
		return NULL;
	}
	result[stored] = '\0';
	char *final = realloc(result,stored+1);
	return (final==NULL)? result : final;
}

bool is_operator(char ch){
	if(strchr("=.+-*/",ch)!=NULL) return true;
	return false;
}
int double_capacity(Token** list,int items,int max){
	if(items==max){
		Token* temp = realloc(*list,max*2*sizeof(Token));
		if(temp!=NULL){
			*list = temp;
			return max*2;
		}
	}
	return max;
}
void printTokens(Token* tokens,char* Data){
	int i=0;
	char sub[30];
	while(tokens[i].type != END_TOK){
		Token tk = tokens[i];
		i++;
		printf("{line:%d, col:%d} ",tk.line,tk.col);
		snprintf(sub, sizeof(sub), "%.*s", (int)tk.length, Data + tk.index);
		switch(tk.type){
			case NAME:
				printf("Name : %s ",sub);
				break;
			case INTEGER:
				printf("Integer : %s ",sub);
				break;
			case FLOAT:
				printf("Float : %s ",sub);
				break;
			case LPAR:
				printf(" ( ");
				break;
			case RPAR:
				printf(" ) ");
				break;
			case U_OP:
				printf("Unary Op : %s ",sub);
				break;
			case B_OP:
				printf("Op : %s ",sub);
				break;
			case INDENT:
				printf("Indent\n");
				break;
			case DEDENT:
				printf("Dedent\n");
				break;
			case NL:
				printf("NL\n");
				break;
			case ASSIGN:
				printf("= ");
				break;
			default:
				printf("Null token\n");
		}
	}
	printf("\n");
}
void freeTokens(Token* tokens){
	free(tokens);
}
Token* Lex(char* Data){
	int line=0,col=0,index=0,length=strlen(Data);
	int num_indent = 0;
	bool found_char = false;
	int items=0,max_len=20;
	Token* root =(Token*)malloc(max_len*sizeof(Token));
	while(index<length){
		char ch = Data[index];
		if(ch=='\t' && !found_char){// tab indents
			int start = index++;
			int spaces = 4;
			int indents =1;
			while(Data[index]=='\t'){
				indents++;index++;spaces+=4;
			}
			if(isalnum(Data[index]) || is_operator(Data[index])) found_char = true; 	
			if(num_indent < indents){  // indentation 
				int diff = indents - num_indent;
				col = 4 * num_indent;
				for(int i=0;i<diff;i++){
					Token tk = {.type=INDENT, .index=start, .length=4, .line=line, .col=col};
					root[++items-1] = tk;
					max_len = double_capacity(&root,items,max_len);
					col += 4;
				}
			}
			else{  // dedentation 
				for(int i=0;i<num_indent-indents;i++){
					Token tk = {.type=DEDENT, .index=start, .length=4, .line=line, .col=col};
					root[++items-1] = tk;
					max_len = double_capacity(&root,items,max_len);
				}
				col += spaces;
			}
			num_indent = indents;
		}
		else if(ch==' ' && !found_char){ // White space indents
			int start = index++;col++;
			int spaces =1;
			while(Data[index]==' '){
				spaces++;index++;col++;
			}
			if(isalnum(Data[index]) || is_operator(Data[index])) found_char = true; 	
			int indents = spaces/4;
			if(num_indent < indents){  // indentation 
				for(int i=0;i<indents-num_indent;i++){
					Token tk = {.type=INDENT, .index=start, .length=4, .line=line, .col=col};
					root[++items-1] = tk;
					max_len = double_capacity(&root,items,max_len);
					start += 4;
				}
			}
			else{  // dedentation 
				for(int i=0;i<num_indent-indents;i++){
					Token tk = {.type=DEDENT, .index=start, .length=4, .line=line, .col=col};
					root[++items-1] = tk;
					max_len = double_capacity(&root,items,max_len);
					start += 4;
				}
			}
			num_indent = indents;
		}
		else if(isalpha(ch)){ // Names
			found_char = true;
			int len = 1,start=index++;
			while(isalnum(Data[index]) || Data[index]=='_'){
				len++;index++;
			}
			if(Data[index]=='.'){} // For callable Token like module or class object
			else{
				Token tk = {.type = NAME, .index = start, .length = len, .line = line, .col = col};
				root[++items-1] = tk;
				max_len = double_capacity(&root,items,max_len);
			}
			//printf("start : %d, len : %d, col : %d\n",start,len,col);
			col += len;
		}
		else if(isdigit(ch)){ //Numbers
			found_char = true;
			int len=1,start = index++;
			TokenType t = INTEGER;
			while(isdigit(Data[index])){
				len++;index++;
			}
			if(Data[index]=='.'){  // Float numbers
				len++;index++;
				while(isdigit(Data[index])){
					len++;index++;
				}
				t = FLOAT;
			}
			Token tk = {.type = t, .index = start, .length = len, .line = line, .col = col};
			//printf("start : %d, len : %d\n",start,len);
			col += len;
			root[++items-1] = tk;
			max_len = double_capacity(&root,items,max_len);
		}
		else if(ch=='\n'){ // change for new line
			Token tk = {.type=NL, .index = index++, .length = 1, .line = line++, .col = col};
			root[++items-1] = tk;
			max_len = double_capacity(&root,items,max_len);
			col=0;
			found_char = false;
		}
		else if(ch=='('){ // Left par
			found_char = true;
			Token tk = {.type = LPAR, .index = index++, .length = 1, .line = line, .col = col++};
			root[++items-1] = tk;
			max_len = double_capacity(&root,items,max_len);
		}
		else if(ch==')'){ // Right par
			Token tk = {.type = RPAR, .index = index++, .length = 1, .line = line, .col = col++};
			root[++items-1] = tk;
			max_len = double_capacity(&root,items,max_len);
		}
		else if(is_operator(ch)){ // Operator
			int len =1,start = index++;
			found_char = true;
			TokenType oper;
			if(ch=='='){
			  oper = ASSIGN;
			  if(Data[index]=='='){
			  	oper=B_OP;
			  	len++;index++;
			  }
			}
			else{
				 if(is_operator(Data[index])){ // Double character operator
					len++;
					oper =(Data[index++]=='=')? B_OP:U_OP;
				}
				if(len==1 && Data[start-1]==' ' && (isalpha(Data[index])||isdigit(Data[index]))){
					oper = U_OP;
				}
			}
			Token tk = {.type = oper, .index = start, .length = len, .line = line, .col = col};
			col += len;
			root[++items-1] = tk;
			max_len = double_capacity(&root,items,max_len);
		}
		else{ // skips white space or other unknown characters
			col++;index++;
		}
	} 
	
	// Add a End token to stop in loops
	if(items == max_len){
		Token* temp = realloc(root,(max_len+1)*sizeof(Token));
		if(temp!=NULL){
			root = temp;
		}
	}
	Token tk = {.type=END_TOK, .index=index, .length=1, .line=line, .col=col};
	root[items] = tk;
	return root;
}