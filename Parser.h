#ifndef Parser_H
#define Parser_H
#include "Lexer.c"
#include <stdbool.h>
// TODO : Instead of a single compare or assign type, will add specific types : eg - Less_Than
typedef enum{
	SUB,ADD,MUL,DIV,EXP,ASSIGN,COMPARE,PLUS,MINUS,NOT,INCR,DECR,NONE
}OPType;

typedef enum{
	AssignNode,BiOpNode,UnOpNode,IntNode,FloatNode
} NodeType;
typedef struct{
	NodeType type;
}ASTNode;
typedef struct{
	ASTNode node;
	Token tk;
	char* varName;
	ASTNode* value;
}Assign;
typedef struct{
	ASTNode node;
	ASTNode* L,R;
	OPType op;
}BiOp;
typedef struct{
	ASTNode node;
	ASTNode* Operand;
	OPType op;
}UnOp;
typedef struct{
	ASTNode node;
	int data;
}IntegerNode;
typedef struct{
	ASTNode node;
	float data;
}FloatNode;
ASTNode* parseTokens(Token*);
void printAST(ASTNode*);
#endif