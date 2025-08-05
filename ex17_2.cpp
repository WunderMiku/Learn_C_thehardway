#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE]; // 数据域
    int top; // 栈顶指针
} ArrayStack;

// 初始化栈
void initStack(ArrayStack *s) {
    s->top = -1;
}

// 入栈
void push(ArrayStack *s, int val) {
    if (s->top == MAX_SIZE - 1) {
        printf("栈已满\n");
    } else {
    	s->data[++s->top] = val;
	}
}

// 出栈
void pop(ArrayStack *s) {
    if (s->top == -1) {
        printf("栈中无数据");
    } else {
    	s->top--;
    }
}

// 查看栈顶
int top(ArrayStack *s) {
    if (s->top == -1) {
		printf("栈中无数据");
	}
    return s->data[s->top];
}

bool empty(ArrayStack *s) {
	if(s->top == -1) {
		return true;
	} else {
		return false;
	}
}

int size(ArrayStack *s) {
	return (s->top + 1);
}

int main() {
    ArrayStack s;
    initStack(&s);
    
    push(&s, 10);
    push(&s, 20);
    
    int top_val;
    top_val = top(&s);
    printf("栈顶元素: %d\n", top_val);
	
	pop(&s);
	top_val = top(&s);
	printf("栈顶元素:%d\n", top_val);	

	push(&s, 30);

	if(empty(&s)) {
		printf("栈已空\n");
	} else {
		printf("栈中有 %d 个数据\n", size(&s));
	}
}

