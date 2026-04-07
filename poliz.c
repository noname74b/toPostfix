#include <stdio.h>
#include <ctype.h>
#include "stack.h"

int priority(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main() {
    initstack();
    char sym;
    int flag = 0;
    while ((sym = getchar()) != '\n') {
        if (sym=='('){
            push(sym);
            flag = 0;
        } else if (sym=='+' || sym=='*' || sym=='-' || sym=='/') {
            if (sym == '-' && !flag) {
                putchar('0');
            }
            putchar(' ');
            while (!isempty() && priority(check()) >= priority(sym) && check() != '(') {
                putchar(pop());
                putchar(' ');
            }
            push(sym);
            flag = 0;
        } else if (sym == ')') {
            while (!isempty() && check() != '(') {
                putchar(' ');
                putchar(pop());
            }
            pop();
        } else if (sym == ' ') {
            continue;
        } else {
            putchar(sym);
            flag = 1;
        }
    } 
    while (!isempty()) {
        putchar(' ');
        putchar(pop());
    }
    return 0;
}
