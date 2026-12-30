#ifndef Parser_H
#define Parser_H
#include "Lexer.c"
typedef enum{
	SUB,ADD,MUL,DIV,EXP,ASSIGN,COMPARE,MEMBER
}BiOPType;
typedef enum{
	PLUS,MINUS,NOT,INCR,DECR
}UnOPType;
typedef enum{
	AssignNode,BiOpNode,UnOpNode,IntNode,FloatNode
} NodeType;
typedef struct{
	NodeType type;
}ASTNode;
typedef struct{
	ASTNode node;
	char* varName;
	ASTNode* value;
}Assign;
typedef struct{
	ASTNode node;
	ASTNode* L,R;
	BiOPType op;
}BiOp;
typedef struct{
	ASTNode node;
	ASTNode* Operand;
	UnOPType op;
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