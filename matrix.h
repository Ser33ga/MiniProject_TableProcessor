#ifndef MATRIX_H
#define MATRIX_H

#define MAX_ROWS 20
#define MAX_COLS 20
#define MIN_DIM 1
#define RAND_MIN -10.0
#define RAND_MAX_VAL 10.0
#define RAND_SCALE 10.0
#define FILL_MANUAL 1
#define FILL_RANDOM 2
#define EPS 1e-9

#define MENU_EXIT 0
#define MENU_CREATE 1
#define MENU_PRINT 2
#define MENU_INFO 3
#define MENU_ROW_OPS 4
#define MENU_COL_OPS 5
#define MENU_PROCESS 6
#define MENU_RESULT 7

void clear_input_buffer(void);
int read_int_range(const char *prompt, int min_val, int max_val, int *out_value);
int read_double(const char *prompt, double *out_value);

int input_matrix_manual(double matrix[][MAX_COLS], int rows, int cols);
void fill_matrix_random(double matrix[][MAX_COLS], int rows, int cols);
void copy_matrix(double src[][MAX_COLS], double dst[][MAX_COLS], int rows, int cols);

void print_matrix(double matrix[][MAX_COLS], int rows, int cols);
void print_special_result(double matrix[][MAX_COLS], int flags[][MAX_COLS],
	int rows, int cols, int special_count);

double matrix_sum(double matrix[][MAX_COLS], int rows, int cols);
double matrix_average(double matrix[][MAX_COLS], int rows, int cols);
void matrix_min_max(double matrix[][MAX_COLS], int rows, int cols,
	double *min_val, int *min_row, int *min_col,
	double *max_val, int *max_row, int *max_col);
void print_general_info(double matrix[][MAX_COLS], int rows, int cols);

double row_sum(double matrix[][MAX_COLS], int cols, int row);
double row_average(double matrix[][MAX_COLS], int cols, int row);
void row_min_max(double matrix[][MAX_COLS], int cols, int row,
	double *min_val, double *max_val);
void print_row_operations(double matrix[][MAX_COLS], int rows, int cols, int row);

double col_sum(double matrix[][MAX_COLS], int rows, int col);
double col_average(double matrix[][MAX_COLS], int rows, int col);
void col_min_max(double matrix[][MAX_COLS], int rows, int col,
	double *min_val, double *max_val);
void print_col_operations(double matrix[][MAX_COLS], int rows, int cols, int col);

int find_special_elements(double matrix[][MAX_COLS], int flags[][MAX_COLS],
	int rows, int cols);

#endif
