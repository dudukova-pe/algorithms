#include <stdio.h>
#include <stdlib.h>
#include "../garden/garden.h"

typedef struct Elem {
	void* data;
	struct Elem* next;
	struct Elem* prev;
} Elem;

typedef struct Stack {
	Elem* head;
} Stack;

Matrix* take_last_garden(Stack* stack) {
	if (stack == NULL) {
		return NULL;
	}
	if (stack->head == NULL) {
		return NULL;
	}
	return stack->head->prev->data;
}

Matrix* take_prev_garden(Stack* stack) {
	if (stack == NULL) {
		return NULL;
	}
	if (stack->head == NULL) {
		return NULL;
	}
	if (stack->head->next == stack->head) {
		return NULL;
	}
	return stack->head->prev->prev->data;
}

int count_stack_elems(Stack* stack) {
	if (stack == NULL) {
		return 0;
	}
	if (stack->head == NULL) {
		return 0;
	}
	if (stack->head->next == stack->head) {
		return 1;
	}
	int count = 1;
	Elem* ptr = stack->head->next;
	while (ptr != stack->head) {
		ptr = ptr->next;
		count += 1;
	}
	return count;
}

void delete_elem(Elem* elem) {
	delete_garden(elem->data);
	free(elem);
}

Stack* create_stack() {
	return (Stack*)calloc(1, sizeof(Stack));
}

int delete_stack(Stack* stack) {
	if (stack == NULL) {
		return 0;
	}
	if (stack->head == NULL) {
		free(stack);
		return 0;
	}
	if (stack->head == stack->head->prev) {
		delete_elem(stack->head);
		free(stack);
		return 0;
	}
	Elem* ptr = stack->head;
	stack->head->prev->next = NULL;
	while (ptr != NULL) {
		Elem* ptr_prev = ptr;
		ptr = ptr_prev->next;
		delete_elem(ptr_prev);
	}
	free(stack);
	return 0;
}

Elem* make_last_elem(void* element) {
	Elem* elem = (Elem*)calloc(1, sizeof(Elem));
	elem->data = element;
	return elem;
}

int stack_push(Stack* stack, void* element) {
	Elem* elem = make_last_elem(element);
	if (stack->head == NULL) {
		stack->head = elem;
		stack->head->prev = stack->head;
		stack->head->next = stack->head;
		return 0;
	}
	stack->head->prev->next = elem;
	elem->prev = stack->head->prev;
	elem->next = stack->head;
	stack->head->prev = elem;
	return 0;
}

int stack_pop(Stack* stack) {
	if (stack == NULL) {
		return 1;
	}
	if (stack->head == NULL) {
		return 1;
	}
	if (stack->head->next == stack->head) {
		delete_elem(stack->head);
		stack->head = NULL;
		return 1;
	}
	stack->head->prev = stack->head->prev->prev;
	delete_elem(stack->head->prev->next);
	stack->head->prev->next = stack->head;
	return 0;
}
