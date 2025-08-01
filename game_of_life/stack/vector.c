#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "../entering/entering.h"
#include "../garden/garden.h"

#define NAX_SIZE 10

typedef struct Stack {
	int size;
	void** data;
	int top;
	int count;
} Stack;

Matrix* take_last_garden(Stack* stack) {
	if (stack == NULL) {
		return NULL;
	}
	if (stack->count == 0) {
		return NULL;
	}
	if (stack->top == 0) {
		return stack->data[stack->size - 1];
	}
	return stack->data[stack->top - 1];
}

Matrix* take_prev_garden(Stack* stack) {
	if (stack == NULL) {
		return NULL;
	}
	if (stack->size == 1) {
		return NULL;
	}
	if (stack->count < 2) {
		return NULL;
	}
	if (stack->top == 0) {
		return stack->data[stack->size - 2];
	}
	if (stack->top == 1) {
		return stack->data[stack->size - 1];
	}
	return stack->data[stack->top - 2];
}

int count_stack_elems(Stack* stack) {
	return stack->count;
}

Stack* create_stack() {
	printf("Введите размер вектора: ");
	int n = 0;
	int check_enter = inputint(&n, 1, INT_MAX);
	if (check_enter == EOF) {
		return NULL;
	}
	if (n == 1) {
		printf("Осторожно! Программа не сможет проверять цикличность последующих шагов\n");
	}
	Stack* stack = (Stack*)calloc(1, sizeof(Stack));
	stack->size = n;
	stack->data = (void**)calloc(stack->size, sizeof(void*));
	stack->top = 0;
	stack->count = 0;
	return stack;
}

int delete_stack(Stack* stack) {
	if (stack == NULL) {
		return 0;
	}
	if (stack->count > 0) {
		int counter = stack->size;
		if (stack->count < stack->size) {
			counter = stack->count;
		}
		for (int i = 0; i < counter; i++) {
			delete_garden(stack->data[i]);
		}
	}
	free(stack->data);
	free(stack);
	return 0;
}

int stack_push(Stack* stack, void* element) {
	if (stack->count >= stack->size) {
		delete_garden(stack->data[stack->top]);
	}
	(stack->data)[stack->top] = element;
	stack->count += 1;
	if (stack->count > stack->size) {
		stack->count = stack->size;
	}
	stack->top += 1;
	if (stack->top == stack->size) {
		stack->top = 0;
	}
	return 0;
}

int stack_pop(Stack* stack) {
	if (stack->count == 0) {
		return 1;
	}
	stack->top -= 1;
	if (stack->top == -1) {
		stack->top = stack->size - 1;
	}
	delete_garden(stack->data[stack->top]);
	stack->count -= 1;
	if (stack->count == 0) {
		return 1;
	}
	return 0;
}
