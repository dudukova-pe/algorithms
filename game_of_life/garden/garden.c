#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <string.h>
#include "../entering/entering.h"

typedef struct Line {
	int count_elems;
	char* string;
} Line;

typedef struct Matrix {
	int count_lines;
	Line* lines;
} Matrix;

void print_garden(const Matrix* matrix) {
	for (int i = 0; i < matrix->count_lines; i++) {
		printf("%s\n", matrix->lines[i].string);
	}
}

void delete_garden(Matrix* matrix) { // не трогать больше вообще никогда в жизни она нормально работает
	for (int i = 0; i < matrix->count_lines; i++) {
		free(matrix->lines[i].string);
	}
	free(matrix->lines);
	free(matrix);
}

Matrix* make_empty_garden(const int strings, const int collumns) {
	Matrix* empty_garden = (Matrix*)calloc(1, sizeof(Matrix));
	empty_garden->count_lines = strings;
	empty_garden->lines = (Line*)calloc(empty_garden->count_lines, sizeof(Line));
	for (int i = 0; i < empty_garden->count_lines; i++) {
		empty_garden->lines[i].count_elems = collumns;
		empty_garden->lines[i].string = (char*)calloc(empty_garden->lines[i].count_elems + 1, sizeof(char));
		for (int j = 0; j < empty_garden->lines[i].count_elems; j++) {
			empty_garden->lines[i].string[j] = ' ';
		}
	}
	return empty_garden;
}

int check_empty_garden(const Matrix* garden) {
	int check = 0;
	Matrix* empty_garden = make_empty_garden(garden->count_lines, garden->lines[0].count_elems);
	for (int i = 0; i < garden->count_lines; i++) {
		if (strcmp(garden->lines[i].string, empty_garden->lines[i].string) != 0) {
			check = 1;
		}
	}
	delete_garden(empty_garden);
	return check;
}

int gardens_identity(const Matrix* garden1, const Matrix* garden2) {
	if ((garden1 == NULL) || (garden2 == NULL)) {
		return 1;
	}
	int check = 0;
	for (int i = 0; i < garden1->count_lines; i++) {
		if (strcmp(garden1->lines[i].string, garden2->lines[i].string) != 0) {
			check = 1;
		}
	}
	return check;
}

void put_error_exit(char* str, Matrix* matrix, FILE* file) {
	free(str);
	delete_garden(matrix);
	fclose(file);
}

char* format_filename(char* filename) {
	int size = strlen(filename);
	if (filename[size - 1] == ' ') {
		filename[size - 1] = '\0';
	}
	return filename;
}

Matrix* put_garden(char* filename) {
	filename = format_filename(filename);
	if (access(filename, 0) != 0) {
		printf("Не удалось найти файл\n");
		return NULL;
	}
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		printf("Не удалось открыть файл\n");
		fclose(file);
		return NULL;
	}
	Matrix* garden = (Matrix*)calloc(1, sizeof(Matrix));
	garden->count_lines = 0;
	int columns = -1;
	while (1) {
		char* str = txt_readline(file);
		if (str == NULL) {
			break;
		}
		int len_str = strlen(str);
		if (columns == -1) {
			columns = len_str;
		}
		if (len_str != columns) {
			printf("В файле содержится непрямоугольная матрица (%d строка)\n", garden->count_lines + 1);
			put_error_exit(str, garden, file);
			return NULL;
		}
		for (int i = 0; i < columns; i++) {
			if ((str[i] != ' ') && (str[i] != '#')) {
				printf("Содержимое файла не соответствует формату\n");
				put_error_exit(str, garden, file);
				return NULL;
			}
		}
		garden->count_lines += 1;
		garden->lines = (Line*)realloc(garden->lines, garden->count_lines * sizeof(Line));
		garden->lines[garden->count_lines - 1].count_elems = len_str;
		garden->lines[garden->count_lines - 1].string = str;
	}
	if ((columns < 3) || (garden->count_lines < 3)) {
		printf("В файле содержится поле слишком маленького размера\n");
		put_error_exit(NULL, garden, file);
		return NULL;
	}
	fclose(file);
	return garden;
}

int count_neigh(const Matrix* garden, int x, int y) {
	int x_prev = x - 1;
	int x_next = x + 1;
	int y_prev = y - 1;
	int y_next = y + 1;
	int count = 0;
	if (x == 0) {
		x_prev = garden->lines[0].count_elems - 1;
	}
	if (x == (garden->lines[0].count_elems - 1)) {
		x_next = 0;
	}
	if (y == 0) {
		y_prev = garden->count_lines - 1;
	}
	if (y == (garden->count_lines - 1)) {
		y_next = 0;
	}
	count += (garden->lines[y_prev].string[x_prev] == '#');
	count += (garden->lines[y_prev].string[x] == '#');
	count += (garden->lines[y_prev].string[x_next] == '#');
	count += (garden->lines[y].string[x_prev] == '#');
	count += (garden->lines[y].string[x_next] == '#');
	count += (garden->lines[y_next].string[x_prev] == '#');
	count += (garden->lines[y_next].string[x] == '#');
	count += (garden->lines[y_next].string[x_next] == '#');
	return count;
}

Matrix* make_new_garden(const Matrix* garden) {
	Matrix* new_garden = make_empty_garden(garden->count_lines, garden->lines[0].count_elems);
	for (int i = 0; i < garden->count_lines; i++) {
		for (int j = 0; j < garden->lines[i].count_elems; j++) {
			int count_neighbors = count_neigh(garden, j, i);
			if ((count_neighbors == 2) || (count_neighbors == 3)) {
				new_garden->lines[i].string[j] = '#';
			}
		}
	}
	return new_garden;
}