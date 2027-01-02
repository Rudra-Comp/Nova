#include "Parser.h"
#include <stdbool.h>
#include <string.h>
#define MAX 50

void copy_substring(char *dst, const char *src, size_t start_index, size_t length) {
    memcpy(dst, src + start_index, length);
    dst[length] = '\0';
}
Operator makeOperator(Token tk,const char* Data){
	if(tk.type != U_OP || tk.type != B_OP) return NONE;
	char opr[3]; // operator size max 2 exclusing /0
	copy_substring(opr,Data,tk.index,tk.len);
	if(tk.type==U_OP){
		if(strcmp(opr,"+")==0) return PLUS;
		if(strcmp(opr,"-")==0) return MINUS;
		if(strcmp(opr,"!")==0) return NOT;
		if(strcmp(opr,"++")==0) return INCR;
		if(strcmp(opr,"--")==0) return DECR;
	}
	else{
		if(strcmp(opr,"+")==0) return ADD;
		if(strcmp(opr,"-")==0) return SUB;
		if(strcmp(opr,"*")==0) return MUL;
		if(strcmp(opr,"/")==0) return DIV;
		if(strcmp(opr,"**")==0) return EXP;
		if(strcmp(opr,"=")==0) return ASSIGN;
		if(strcmp(opr,"+=")==0) return ASSIGN;
		if(strcmp(opr,"-=")==0) return ASSIGN;
		if(strcmp(opr,"*=")==0) return ASSIGN;
		if(strcmp(opr,"/=")==0) return ASSIGN;
		if(strcmp(opr,"<=")==0) return COMPARE;
		if(strcmp(opr,">=")==0) return COMPARE;
		if(strcmp(opr,"==")==0) return COMPARE;
		if(strcmp(opr,"!=")==0) return COMPARE;
	}
	return NONE;
}

ASTNode *UnaryParse(Operator op,ASTNode nd){
	// Makes a Unary operation AST Node
	uop->op = op;
	uop->Operand = nd;
	return (ASTNode*)uop;
}

int checkPower(Operator curr,Operator prev){
	// curr is a binary operator always
	if(prev==PLUS||prev==MINUS||prev==NOT||prev==INCR||prev==DECR) return 1;
	if(curr==ADD || curr==SUB){
		if(prev==ADD || prev==SUB) return 0;
		else return 1;
	}
	else if(curr==MUL || curr==DIV){
		if(prev==MUL || prev==DIV) return 0;
		else if(prev==EXP || prev==COMPARE || prev==ASSIGN) return 1;
		else return -1;
	}
	else if
ASTNode *AssignParse(Token * tokens, char *Data, int *idx){
	int index = *idx;
	// define stacks for Parse
	Operator *Op_stack[MAX];
	ASTNode *Node_stack[MAX];
	int op_top = -1, node_top = -1;
	// Loop until the line ends
	while (tokens[index].type != NL){
		switch (tokens[index].type)
		{
		// if a unary operator
		case U_OP:
			Operator curr_op = makeOperator(tokens[index],Data);
			while ((Op_stack[op_top]==PLUS||Op_stack[op_top]==MINUS||
				Op_stack[op_top]==NOT||Op_stack[op_top]==INCR||Op_stack[op_top]==DECR) && op_top!=-1){
				Node_stack[node_top] = UnaryParse(Op_stack[op_top],Node_stack[node_top]);
				op_top--;
			}
			Op_stack[++op_top] = curr_op;
			break;
		