#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "matrix.h"

#define MENU_PROMPT_LEN 128

static void print_menu(void);

/*
 * Назначение: точка входа программы; настраивает локализацию консоли,
 *   хранит текущую матрицу и управляет циклом главного меню.
 * Параметры:
 *   нет.
 * Возвращаемое значение:
 *   0 при нормальном завершении программы.
 */
int main(void) {
	double matrix[MAX_ROWS][MAX_COLS] = { { 0.0 } };
	double processed_matrix[MAX_ROWS][MAX_COLS] = { { 0.0 } };
	int special_flags[MAX_ROWS][MAX_COLS] = { { 0 } };
	int rows;
	int cols;
	int result_rows;
	int result_cols;
	int has_matrix;
	int has_result;
	int special_count;
	int choice;
	int new_rows;
	int new_cols;
	int fill_mode;
	int row_index;
	int col_index;
	char prompt[MENU_PROMPT_LEN];

#ifdef _WIN32
	system("chcp 1251 > nul");
	setlocale(LC_CTYPE, "RUS");
#else
	setlocale(LC_CTYPE, "");
#endif
	srand((unsigned int)time(NULL));

	rows = 0;
	cols = 0;
	result_rows = 0;
	result_cols = 0;
	has_matrix = 0;
	has_result = 0;
	special_count = 0;
	choice = MENU_EXIT;

	printf("Консольный табличный процессор (вариант 2 - \"особые\" элементы матрицы)\n");

	do {
		printf("\n");
		print_menu();
		if (!read_int_range("Ваш выбор: ", MENU_EXIT, MENU_RESULT, &choice)) {
			choice = MENU_EXIT;
			break;
		}
		printf("\n");

		switch (choice) {
		case MENU_CREATE:
			snprintf(prompt, sizeof(prompt),
				"Введите количество строк (%d..%d): ", MIN_DIM, MAX_ROWS);
			if (!read_int_range(prompt, MIN_DIM, MAX_ROWS, &new_rows)) {
				choice = MENU_EXIT;
				break;
			}

			snprintf(prompt, sizeof(prompt),
				"Введите количество столбцов (%d..%d): ", MIN_DIM, MAX_COLS);
			if (!read_int_range(prompt, MIN_DIM, MAX_COLS, &new_cols)) {
				choice = MENU_EXIT;
				break;
			}

			printf("Выберите способ заполнения таблицы:\n");
			printf("%d - ввод элементов с клавиатуры\n", FILL_MANUAL);
			printf("%d - заполнение случайными числами (от %.1f до %.1f)\n",
				FILL_RANDOM, RAND_MIN, RAND_MAX_VAL);
			if (!read_int_range("Способ заполнения: ", FILL_MANUAL, FILL_RANDOM, &fill_mode)) {
				choice = MENU_EXIT;
				break;
			}

			if (fill_mode == FILL_MANUAL) {
				if (input_matrix_manual(matrix, new_rows, new_cols)) {
					rows = new_rows;
					cols = new_cols;
					has_matrix = 1;
					has_result = 0;
					printf("Таблица размером %d x %d создана.\n", rows, cols);
				}
				else {
					choice = MENU_EXIT;
					break;
				}
			}
			else {
				fill_matrix_random(matrix, new_rows, new_cols);
				rows = new_rows;
				cols = new_cols;
				has_matrix = 1;
				has_result = 0;
				printf("Таблица размером %d x %d заполнена случайными числами.\n", rows, cols);
			}
			break;

		case MENU_PRINT:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else {
				print_matrix(matrix, rows, cols);
			}
			break;

		case MENU_INFO:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else {
				print_general_info(matrix, rows, cols);
			}
			break;

		case MENU_ROW_OPS:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else {
				snprintf(prompt, sizeof(prompt),
					"Введите индекс строки (0..%d): ", rows - 1);
				if (!read_int_range(prompt, 0, rows - 1, &row_index)) {
					choice = MENU_EXIT;
					break;
				}
				print_row_operations(matrix, rows, cols, row_index);
			}
			break;

		case MENU_COL_OPS:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else {
				snprintf(prompt, sizeof(prompt),
					"Введите индекс столбца (0..%d): ", cols - 1);
				if (!read_int_range(prompt, 0, cols - 1, &col_index)) {
					choice = MENU_EXIT;
					break;
				}
				print_col_operations(matrix, rows, cols, col_index);
			}
			break;

		case MENU_PROCESS:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else {
				copy_matrix(matrix, processed_matrix, rows, cols);
				special_count = find_special_elements(processed_matrix, special_flags, rows, cols);
				result_rows = rows;
				result_cols = cols;
				has_result = 1;
				printf("Индивидуальное задание (вариант 2) выполнено.\n");
				printf("Найдено \"особых\" элементов: %d.\n", special_count);
				printf("Для просмотра подробного результата выберите пункт %d.\n", MENU_RESULT);
			}
			break;

		case MENU_RESULT:
			if (!has_matrix) {
				printf("Таблица еще не создана. Сначала выберите пункт %d.\n", MENU_CREATE);
			}
			else if (!has_result) {
				printf("Индивидуальное задание еще не выполнялось. Сначала выберите пункт %d.\n",
					MENU_PROCESS);
			}
			else {
				print_special_result(processed_matrix, special_flags,
					result_rows, result_cols, special_count);
			}
			break;

		case MENU_EXIT:
			printf("Завершение работы программы.\n");
			break;

		default:
			printf("Неизвестный пункт меню.\n");
			break;
		}
	} while (choice != MENU_EXIT);

	return 0;
}

/*
 * Назначение: выводит пункты главного меню табличного процессора.
 * Параметры:
 *   нет.
 * Возвращаемое значение:
 *   нет.
 * Исходную матрицу не использует и не изменяет.
 */
static void print_menu(void) {
	printf("ТАБЛИЧНЫЙ ПРОЦЕССОР\n");
	printf("%d. Создать / заполнить таблицу\n", MENU_CREATE);
	printf("%d. Показать таблицу\n", MENU_PRINT);
	printf("%d. Общая информация о таблице\n", MENU_INFO);
	printf("%d. Операции со строками\n", MENU_ROW_OPS);
	printf("%d. Операции со столбцами\n", MENU_COL_OPS);
	printf("%d. Выполнить индивидуальное задание\n", MENU_PROCESS);
	printf("%d. Показать результат обработки\n", MENU_RESULT);
	printf("%d. Выход\n", MENU_EXIT);
}
