#include <stdio.h>
#include "readline/readline.h"
#include <stdlib.h>
#include "./entering/entering.h"
#include "./garden/garden.h"
#include "./stack/stack.h"

int check_answer(const char* msg) {
	int check = 2;
	const char* answ_pos = "yes";
	const char* answ_neg = "no";
	while (check == 2) {
		printf("%s", msg);
		char* str = readline("");
		if (str == NULL) {
			free(str);
			return EOF;
		}
		if (strcmp(str, answ_pos) == 0) {
			check = 1;
		}
		if (strcmp(str, answ_neg) == 0) {
			check = 0;
		}
		free(str);
	}
	return check;
}

int cry() {
	int check = check_answer("Вы уверены, что хотите удалить последний существующий элемент? (yes/no) ");
	if (check != 1) {
		return check;
	}
	check = check_answer("После этого программа завершит свою работу и вам нужно будет запускать всё заново (yes/no) ");
	if (check != 1) {
		return check;
	}
	check = check_answer("Для завершения программы можно было просто нажать Ctrl+D (yes/no) ");
	if (check != 1) {
		return check;
	}
	check = check_answer("Побойтесь Бога (yes/no) ");
	if (check != 1) {
		return check;
	}
	check = check_answer("Он всё видит (yes/no) ");
	if (check != 1) {
		return check;
	}
	const char* exit_msg = "I am fully aware of my responsibility for what is happening and accept all consequences";
	printf("Хорошо. В таком случае напишите: \"%s\"\nCtrl+D ещё не поздно ввести)\n", exit_msg);
	char* str = readline("> ");
	while (strcmp(str, exit_msg) != 0) {
		if (str == NULL) {
			return EOF;
		}
		printf("Вы неверно ввели требуемую команду\n");
		free(str);
		str = readline("> ");
	}
	free(str);
	return 1;
}

int main() {
	printf("Введите имя файла: ");
	char* file = readline("");
	if (file == NULL) {
		free(file);
		return EOF;
	}
	Matrix* garden = put_garden(file);
	free(file);
	if (garden == NULL) {
		return 1;
	}
	Stack* stack = create_stack();
	if (stack == NULL) {
		delete_garden(garden);
		delete_stack(stack);
		return EOF;
	}
	stack_push(stack, garden);
	printf("\e[1;1H\e[2J");
	print_garden(garden);
	char move = ' ';
	while (move != EOF) {
		if (move == 'd') {
			garden = make_new_garden(garden);
			printf("\e[1;1H\e[2J");
			print_garden(garden);
			stack_push(stack, garden);
			if (check_empty_garden(garden) == 0) {
				printf("Игра закончена, в этом поколении нет жизни\n");
//				delete_stack(stack);
				return 0;
			}
			if (gardens_identity(garden, take_prev_garden(stack)) == 0) {
				printf("Игра закончена, поколения больше не будут меняться\n");
				delete_stack(stack);
				return 0;
			}
		}
		if (move == 'a') {
			int check = 1;
/*			if (count_stack_elems(stack) == 1) {
				check = cry();
				if (check == EOF) {
					break;
				}
			}*/
			if (check == 1) {
				if (stack_pop(stack) == 1) {
					printf("Игра завершена, больше нет поколений\n");
					delete_stack(stack); 							// для вектора надо использовать, а для списка не надо
					return 0;
				}
				garden = take_last_garden(stack);
				printf("\e[1;1H\e[2J");
				print_garden(garden);
			}
		}
		move = getchar();
	}
	/*print stack: 
	Elem* ptr = stack->head;
	while (ptr != NULL) {
		print_garden(ptr->data);
		printf("******************************\n");
		ptr = ptr->next;
	}*/
	delete_stack(stack);
	return 0;
}