#ifndef LIST_H
#define LIST_H

typedef struct Stack {
} Stack;

Matrix* take_last_garden(Stack* stack);
Matrix* take_prev_garden(Stack* stack);
int count_stack_elems(Stack* stack);
Stack* create_stack();
int delete_stack(Stack* stack);
int stack_push(Stack* stack, void* element);
int stack_pop(Stack* stack);

#endif /*LIST_H*/
