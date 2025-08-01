#ifndef GARDEN_H
#define GARDEN_H

typedef struct Line {
	int count_elems;
	char* string;
} Line;

typedef struct Matrix {
	int count_lines;
	Line* lines;
} Matrix;

void print_garden(const Matrix* matrix);
void delete_garden(Matrix* matrix);
int check_empty_garden(const Matrix* grden);
int gardens_identity(const Matrix* garden1, const Matrix* garden2);
Matrix* put_garden(const char* filename);
Matrix* make_new_garden(const Matrix* garden);

#endif /*GARDEN_H*/
