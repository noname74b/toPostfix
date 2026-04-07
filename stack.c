#include "stack.h"
#include <stdlib.h>
#include <stdio.h>
#define maxsize 50
static int S[maxsize];
static int top;

void initstack(void){
	top = 0;
}

void push(char x){
    if (top==maxsize) {
	    fprintf(stderr,"Stack already full\n");
	    exit(1);
    }
	S[top++]=x;
}

char check(void) {
	if (isempty()) {
        fprintf(stderr,"Stack is empty\n");
	    exit(1);
	}
	char op = pop();
	push(op);
	return op;
}

char pop(void){
	if (isempty()) {
        fprintf(stderr,"Stack already empty\n");
	    exit(1);
	}
	return S[--top];
}

int isempty(void){
	return  ! top;
}
