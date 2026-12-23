#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <math.h>
#include "matrix.h"

#define PROMPT_BUF_SIZE 32
#define INPUT_BUF_SIZE 128

/*
 * Назначение: очищает буфер стандартного ввода до символа перевода строки
 *   или конца файла.
 * Параметры:
 *   нет.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не использует и не изменяет.
 */
void clear_input_buffer(void) {
	int ch;

	while ((ch = getchar()) != '\n' && ch != EOF) {
	}
}

/*
 * Назначение: запрашивает у пользователя целое число в заданном диапазоне
 *   [min_val; max_val] с проверкой корректности ввода.
 * Параметры:
 *   prompt — текст приглашения для вывода перед вводом;
 *   min_val — минимально допустимое значение;
 *   max_val — максимально допустимое значение;
 *   out_value — указатель на переменную для записи считанного числа.
 * Возвращаемое значение:
 *   1 — если число успешно считано и входит в диапазон [min_val; max_val];
 *   0 — при конце входного потока (EOF) или передаче out_value == NULL.
 * Исходную матрицу не использует и не изменяет.
 */
int read_int_range(const char *prompt, int min_val, int max_val, int *out_value) {
	char buf[INPUT_BUF_SIZE];
	char *endptr;
	long parsed;

	if (out_value == NULL) {
		return 0;
	}

	while (1) {
		if (prompt != NULL) {
			printf("%s", prompt);
		}
		if (fgets(buf, INPUT_BUF_SIZE, stdin) == NULL) {
			return 0;
		}
		if (strchr(buf, '\n') == NULL && !feof(stdin)) {
			clear_input_buffer();
			printf("Ошибка: введите целое число от %d до %d.\n", min_val, max_val);
			continue;
		}

		errno = 0;
		parsed = strtol(buf, &endptr, 10);
		if (endptr != buf && errno != ERANGE &&
			parsed >= (long)INT_MIN && parsed <= (long)INT_MAX &&
			parsed >= (long)min_val && parsed <= (long)max_val) {
			while (*endptr != '\0' && isspace((unsigned char)*endptr)) {
				endptr++;
			}
			if (*endptr == '\0') {
				*out_value = (int)parsed;
				return 1;
			}
		}

		printf("Ошибка: введите целое число от %d до %d.\n", min_val, max_val);
	}
}

/*
 * Назначение: запрашивает у пользователя вещественное число с проверкой
 *   корректности ввода.
 * Параметры:
 *   prompt — текст приглашения для вывода перед вводом;
 *   out_value — указатель на переменную для записи считанного числа.
 * Возвращаемое значение:
 *   1 — если корректное конечное вещественное число успешно считано;
 *   0 — при конце входного потока (EOF) или передаче out_value == NULL.
 * Исходную матрицу не использует и не изменяет.
 */
int read_double(const char *prompt, double *out_value) {
	char buf[INPUT_BUF_SIZE];
	char *endptr;
	double parsed;

	if (out_value == NULL) {
		return 0;
	}

	while (1) {
		if (prompt != NULL) {
			printf("%s", prompt);
		}
		if (fgets(buf, INPUT_BUF_SIZE, stdin) == NULL) {
			return 0;
		}
		if (strchr(buf, '\n') == NULL && !feof(stdin)) {
			clear_input_buffer();
			printf("Ошибка: введите вещественное число.\n");
			continue;
		}

		errno = 0;
		parsed = strtod(buf, &endptr);
		if (endptr != buf && errno != ERANGE && isfinite(parsed)) {
			while (*endptr != '\0' && isspace((unsigned char)*endptr)) {
				endptr++;
			}
			if (*endptr == '\0') {
				*out_value = parsed;
				return 1;
			}
		}

		printf("Ошибка: введите вещественное число.\n");
	}
}

/*
 * Назначение: заполняет матрицу вещественными числами, вводимыми пользователем
 *   с клавиатуры.
 * Параметры:
 *   matrix — заполняемая двумерная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   1 — если все элементы успешно введены;
 *   0 — при недопустимых размерах или досрочном конце ввода (EOF).
 * Изменяет исходную матрицу (записывает новые значения элементов).
 */
int input_matrix_manual(double matrix[][MAX_COLS], int rows, int cols) {
	int i;
	int j;
	double value;
	char prompt[PROMPT_BUF_SIZE];

	if (rows < MIN_DIM || rows > MAX_ROWS || cols < MIN_DIM || cols > MAX_COLS) {
		return 0;
	}

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			snprintf(prompt, sizeof(prompt), "A[%d][%d] = ", i, j);
			if (!read_double(prompt, &value)) {
				return 0;
			}
			matrix[i][j] = value;
		}
	}

	return 1;
}

/*
 * Назначение: заполняет матрицу случайными вещественными числами в диапазоне
 *   от RAND_MIN до RAND_MAX_VAL с шагом 1 / RAND_SCALE.
 * Параметры:
 *   matrix — заполняемая двумерная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   нет.
 * Изменяет исходную матрицу (перезаписывает её элементы случайными числами).
 */
void fill_matrix_random(double matrix[][MAX_COLS], int rows, int cols) {
	int i;
	int j;
	int min_scaled;
	int range;

	if (rows < MIN_DIM || rows > MAX_ROWS || cols < MIN_DIM || cols > MAX_COLS) {
		return;
	}

	min_scaled = (int)(RAND_MIN * RAND_SCALE);
	range = (int)((RAND_MAX_VAL - RAND_MIN) * RAND_SCALE) + 1;

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			matrix[i][j] = (min_scaled + rand() % range) / RAND_SCALE;
		}
	}
}

/*
 * Назначение: копирует активную область размером rows x cols из исходной
 *   матрицы src в матрицу dst.
 * Параметры:
 *   src — исходная матрица;
 *   dst — матрица-приёмник;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу src не изменяет (изменяет матрицу dst).
 */
void copy_matrix(double src[][MAX_COLS], double dst[][MAX_COLS], int rows, int cols) {
	int i;
	int j;

	if (rows < MIN_DIM || rows > MAX_ROWS || cols < MIN_DIM || cols > MAX_COLS) {
		return;
	}

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			dst[i][j] = src[i][j];
		}
	}
}

/*
 * Назначение: выводит матрицу в консоль в выровненном табличном виде
 *   с указанием индексов строк и столбцов.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не изменяет.
 */
void print_matrix(double matrix[][MAX_COLS], int rows, int cols) {
	int i;
	int j;

	printf("Таблица (%d x %d):\n", rows, cols);
	printf("      ");
	for (j = 0; j < cols; j++) {
		printf("%9d", j);
	}
	printf("\n");

	for (i = 0; i < rows; i++) {
		printf("[%2d]  ", i);
		for (j = 0; j < cols; j++) {
			printf("%9.2f", matrix[i][j]);
		}
		printf("\n");
	}
}

/*
 * Назначение: выводит результат выполнения индивидуального задания (вариант 2):
 *   таблицу с отметками "*" у "особых" элементов, их общее количество k
 *   и подробный список с координатами и суммой остальных элементов столбца.
 * Параметры:
 *   matrix — обработанная матрица;
 *   flags — таблица отметок (1 — элемент особый, 0 — обычный);
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов;
 *   special_count — найденное количество "особых" элементов.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не изменяет.
 */
void print_special_result(double matrix[][MAX_COLS], int flags[][MAX_COLS],
	int rows, int cols, int special_count) {
	int i;
	int j;
	int k;
	double other_sum;

	printf("Результат обработки (вариант 2 - \"особые\" элементы матрицы):\n");
	printf("Таблица с отмеченными \"особыми\" элементами (*):\n");

	printf("      ");
	for (j = 0; j < cols; j++) {
		printf("%9d ", j);
	}
	printf("\n");

	for (i = 0; i < rows; i++) {
		printf("[%2d]  ", i);
		for (j = 0; j < cols; j++) {
			if (flags[i][j] != 0) {
				printf("%9.2f*", matrix[i][j]);
			}
			else {
				printf("%9.2f ", matrix[i][j]);
			}
		}
		printf("\n");
	}

	printf("\nКоличество \"особых\" элементов (k): %d\n", special_count);

	if (special_count == 0) {
		printf("\"Особых\" элементов в таблице не найдено.\n");
		return;
	}

	printf("Список \"особых\" элементов:\n");
	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			if (flags[i][j] != 0) {
				other_sum = 0.0;
				for (k = 0; k < rows; k++) {
					if (k != i) {
						other_sum += matrix[k][j];
					}
				}
				printf("  A[%d][%d] = %.2f (сумма остальных в столбце %d: %.2f)\n",
					i, j, matrix[i][j], j, other_sum);
			}
		}
	}
}

/*
 * Назначение: вычисляет сумму всех элементов матрицы.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   сумма всех элементов матрицы.
 * Исходную матрицу не изменяет.
 */
double matrix_sum(double matrix[][MAX_COLS], int rows, int cols) {
	int i;
	int j;
	double sum;

	sum = 0.0;
	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			sum += matrix[i][j];
		}
	}

	return sum;
}

/*
 * Назначение: вычисляет среднее арифметическое всех элементов матрицы.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   среднее арифметическое элементов матрицы (или 0.0 при пустых размерах).
 * Исходную матрицу не изменяет.
 */
double matrix_average(double matrix[][MAX_COLS], int rows, int cols) {
	if (rows <= 0 || cols <= 0) {
		return 0.0;
	}

	return matrix_sum(matrix, rows, cols) / (double)(rows * cols);
}

/*
 * Назначение: находит минимальный и максимальный элементы всей матрицы,
 *   а также их индексы строки и столбца.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов;
 *   min_val — указатель для записи минимального значения;
 *   min_row — указатель для записи индекса строки минимума;
 *   min_col — указатель для записи индекса столбца минимума;
 *   max_val — указатель для записи максимального значения;
 *   max_row — указатель для записи индекса строки максимума;
 *   max_col — указатель для записи индекса столбца максимума.
 * Возвращаемое значение:
 *   нет (результаты возвращаются через указатели).
 * Исходную матрицу не изменяет.
 */
void matrix_min_max(double matrix[][MAX_COLS], int rows, int cols,
	double *min_val, int *min_row, int *min_col,
	double *max_val, int *max_row, int *max_col) {
	int i;
	int j;
	double min_v;
	double max_v;
	int min_r;
	int min_c;
	int max_r;
	int max_c;

	if (rows <= 0 || cols <= 0 || min_val == NULL || min_row == NULL ||
		min_col == NULL || max_val == NULL || max_row == NULL || max_col == NULL) {
		return;
	}

	min_v = matrix[0][0];
	max_v = matrix[0][0];
	min_r = 0;
	min_c = 0;
	max_r = 0;
	max_c = 0;

	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			if (matrix[i][j] < min_v) {
				min_v = matrix[i][j];
				min_r = i;
				min_c = j;
			}
			if (matrix[i][j] > max_v) {
				max_v = matrix[i][j];
				max_r = i;
				max_c = j;
			}
		}
	}

	*min_val = min_v;
	*min_row = min_r;
	*min_col = min_c;
	*max_val = max_v;
	*max_row = max_r;
	*max_col = max_c;
}

/*
 * Назначение: вычисляет и выводит общую информацию о таблице (размеры,
 *   минимум и максимум с координатами, сумму и среднее арифметическое).
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не изменяет.
 */
void print_general_info(double matrix[][MAX_COLS], int rows, int cols) {
	double min_val;
	double max_val;
	double sum;
	double avg;
	int min_row;
	int min_col;
	int max_row;
	int max_col;

	min_val = 0.0;
	max_val = 0.0;
	min_row = 0;
	min_col = 0;
	max_row = 0;
	max_col = 0;

	sum = matrix_sum(matrix, rows, cols);
	avg = matrix_average(matrix, rows, cols);
	matrix_min_max(matrix, rows, cols,
		&min_val, &min_row, &min_col,
		&max_val, &max_row, &max_col);

	printf("Общая информация о таблице:\n");
	printf("  Размер: %d x %d (элементов: %d)\n", rows, cols, rows * cols);
	printf("  Минимальный элемент: %.2f (строка %d, столбец %d)\n", min_val, min_row, min_col);
	printf("  Максимальный элемент: %.2f (строка %d, столбец %d)\n", max_val, max_row, max_col);
	printf("  Сумма всех элементов: %.2f\n", sum);
	printf("  Среднее арифметическое: %.2f\n", avg);
}

/*
 * Назначение: вычисляет сумму элементов заданной строки матрицы.
 * Параметры:
 *   matrix — исходная матрица;
 *   cols — фактическое количество столбцов;
 *   row — индекс строки (0..rows-1).
 * Возвращаемое значение:
 *   сумма элементов строки row.
 * Исходную матрицу не изменяет.
 */
double row_sum(double matrix[][MAX_COLS], int cols, int row) {
	int j;
	double sum;

	sum = 0.0;
	for (j = 0; j < cols; j++) {
		sum += matrix[row][j];
	}

	return sum;
}

/*
 * Назначение: вычисляет среднее арифметическое элементов заданной строки.
 * Параметры:
 *   matrix — исходная матрица;
 *   cols — фактическое количество столбцов;
 *   row — индекс строки (0..rows-1).
 * Возвращаемое значение:
 *   среднее значение строки row (или 0.0 при cols <= 0).
 * Исходную матрицу не изменяет.
 */
double row_average(double matrix[][MAX_COLS], int cols, int row) {
	if (cols <= 0) {
		return 0.0;
	}

	return row_sum(matrix, cols, row) / (double)cols;
}

/*
 * Назначение: находит минимальный и максимальный элементы заданной строки.
 * Параметры:
 *   matrix — исходная матрица;
 *   cols — фактическое количество столбцов;
 *   row — индекс строки (0..rows-1);
 *   min_val — указатель для записи минимума строки;
 *   max_val — указатель для записи максимума строки.
 * Возвращаемое значение:
 *   нет (минимум и максимум записываются по указателям).
 * Исходную матрицу не изменяет.
 */
void row_min_max(double matrix[][MAX_COLS], int cols, int row,
	double *min_val, double *max_val) {
	int j;
	double min_v;
	double max_v;

	if (cols <= 0 || min_val == NULL || max_val == NULL) {
		return;
	}

	min_v = matrix[row][0];
	max_v = matrix[row][0];

	for (j = 1; j < cols; j++) {
		if (matrix[row][j] < min_v) {
			min_v = matrix[row][j];
		}
		if (matrix[row][j] > max_v) {
			max_v = matrix[row][j];
		}
	}

	*min_val = min_v;
	*max_val = max_v;
}

/*
 * Назначение: проверяет индекс строки и выводит её сумму, среднее значение,
 *   минимальный и максимальный элементы.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов;
 *   row — индекс строки (0..rows-1).
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не изменяет.
 */
void print_row_operations(double matrix[][MAX_COLS], int rows, int cols, int row) {
	double sum;
	double avg;
	double min_val;
	double max_val;

	if (row < 0 || row >= rows) {
		printf("Ошибка: индекс строки должен быть от 0 до %d.\n", rows - 1);
		return;
	}

	min_val = 0.0;
	max_val = 0.0;
	sum = row_sum(matrix, cols, row);
	avg = row_average(matrix, cols, row);
	row_min_max(matrix, cols, row, &min_val, &max_val);

	printf("Операции со строкой %d:\n", row);
	printf("  Сумма элементов: %.2f\n", sum);
	printf("  Среднее значение: %.2f\n", avg);
	printf("  Минимальный элемент: %.2f\n", min_val);
	printf("  Максимальный элемент: %.2f\n", max_val);
}

/*
 * Назначение: вычисляет сумму элементов заданного столбца матрицы.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   col — индекс столбца (0..cols-1).
 * Возвращаемое значение:
 *   сумма элементов столбца col.
 * Исходную матрицу не изменяет.
 */
double col_sum(double matrix[][MAX_COLS], int rows, int col) {
	int i;
	double sum;

	sum = 0.0;
	for (i = 0; i < rows; i++) {
		sum += matrix[i][col];
	}

	return sum;
}

/*
 * Назначение: вычисляет среднее арифметическое элементов заданного столбца.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   col — индекс столбца (0..cols-1).
 * Возвращаемое значение:
 *   среднее значение столбца col (или 0.0 при rows <= 0).
 * Исходную матрицу не изменяет.
 */
double col_average(double matrix[][MAX_COLS], int rows, int col) {
	if (rows <= 0) {
		return 0.0;
	}

	return col_sum(matrix, rows, col) / (double)rows;
}

/*
 * Назначение: находит минимальный и максимальный элементы заданного столбца.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   col — индекс столбца (0..cols-1);
 *   min_val — указатель для записи минимума столбца;
 *   max_val — указатель для записи максимума столбца.
 * Возвращаемое значение:
 *   нет (минимум и максимум записываются по указателям).
 * Исходную матрицу не изменяет.
 */
void col_min_max(double matrix[][MAX_COLS], int rows, int col,
	double *min_val, double *max_val) {
	int i;
	double min_v;
	double max_v;

	if (rows <= 0 || min_val == NULL || max_val == NULL) {
		return;
	}

	min_v = matrix[0][col];
	max_v = matrix[0][col];

	for (i = 1; i < rows; i++) {
		if (matrix[i][col] < min_v) {
			min_v = matrix[i][col];
		}
		if (matrix[i][col] > max_v) {
			max_v = matrix[i][col];
		}
	}

	*min_val = min_v;
	*max_val = max_v;
}

/*
 * Назначение: проверяет индекс столбца и выводит его сумму, среднее значение,
 *   минимальный и максимальный элементы.
 * Параметры:
 *   matrix — исходная матрица;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов;
 *   col — индекс столбца (0..cols-1).
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не изменяет.
 */
void print_col_operations(double matrix[][MAX_COLS], int rows, int cols, int col) {
	double sum;
	double avg;
	double min_val;
	double max_val;

	if (col < 0 || col >= cols) {
		printf("Ошибка: индекс столбца должен быть от 0 до %d.\n", cols - 1);
		return;
	}

	min_val = 0.0;
	max_val = 0.0;
	sum = col_sum(matrix, rows, col);
	avg = col_average(matrix, rows, col);
	col_min_max(matrix, rows, col, &min_val, &max_val);

	printf("Операции со столбцом %d:\n", col);
	printf("  Сумма элементов: %.2f\n", sum);
	printf("  Среднее значение: %.2f\n", avg);
	printf("  Минимальный элемент: %.2f\n", min_val);
	printf("  Максимальный элемент: %.2f\n", max_val);
}

/*
 * Назначение: выполняет индивидуальное задание (вариант 2) — поиск "особых"
 *   элементов вещественной матрицы. Элемент matrix[i][j] считается "особым",
 *   если он строго больше суммы остальных элементов своего столбца:
 *   matrix[i][j] > other_sum + EPS, где other_sum — сумма элементов matrix[k][j] при k != i.
 *   Для каждой ячейки в таблицу flags записывается 1 (особый) или 0 (обычный).
 * Предусловия для исходной матрицы:
 *   матрица matrix должна быть предварительно заполнена вещественными числами;
 *   фактические размеры rows и cols должны лежать в пределах
 *   [MIN_DIM; MAX_ROWS] и [MIN_DIM; MAX_COLS].
 * Параметры:
 *   matrix — исходная вещественная матрица;
 *   flags — выходная матрица отметок "особых" элементов;
 *   rows — фактическое количество строк;
 *   cols — фактическое количество столбцов.
 * Возвращаемое значение:
 *   количество k найденных "особых" элементов (0 при некорректных размерах).
 * Исходную матрицу matrix не изменяет (результат записывается в flags).
 */
int find_special_elements(double matrix[][MAX_COLS], int flags[][MAX_COLS],
	int rows, int cols) {
	int i;
	int j;
	int k;
	int count;
	double other_sum;

	if (rows < MIN_DIM || rows > MAX_ROWS || cols < MIN_DIM || cols > MAX_COLS) {
		return 0;
	}

	count = 0;
	for (j = 0; j < cols; j++) {
		for (i = 0; i < rows; i++) {
			other_sum = 0.0;
			for (k = 0; k < rows; k++) {
				if (k != i) {
					other_sum += matrix[k][j];
				}
			}
			if (matrix[i][j] > other_sum + EPS) {
				flags[i][j] = 1;
				count++;
			}
			else {
				flags[i][j] = 0;
			}
		}
	}

	return count;
}
