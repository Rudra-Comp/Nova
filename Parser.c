#include "Parser.h"
#include <stdbool.h>
#define MAX 50
ASTNode *UnaryParse(Token tk,ASTNode nd, char *Data){
	UnOp *uop = (UnOp *)malloc(sizeof(UnOP));
	if (tk.len == 1)	{
		if (Data[tk.index] == '+')	uop->op = PLUS;
		else if (Data[tk.index] == '-')	uop->op = MINUS;
		else uop->op = NOT;
	}
	else	{
		if (Data[tk.index] == '+' && Data[tk.index+1]=='+')	uop->op = INCR;
		else	uop->op = DECR;
	}
	uop->Operand = nd;
	return (ASTNode*)uop;
}

int checkPower(Token curr,Token prev,char* Data){
	if(curr.len==1){
ASTNode *AssignParse(Token * tokens, char *Data, int *idx){
	int index = *idx;
	// define stacks for Parse
	Token *Op_stack[MAX];
	ASTNode *Node_stack[MAX];
	int op_top = -1, node_top = -1;
	// Loop until the line ends
	while (tokens[index].type != NL){
		switch (tokens[index].type)
		{
		// if a unary operator
		case U_OP:
			while (Op_stack[op_top].type == U_OP && op_top!=-1){
				Node_stack[node_top] = UnaryParse(tokens[index],Node_stack[node_top],Data);
				op_top--;
			}
			Op_stack[++op_top] = tokens[index];
			break;
		case B_OP:
			while(op_top!=-1){
				if(checkPower(tokens[index],Op_stack[op_top],Data)<=0){
					BinaryParse()