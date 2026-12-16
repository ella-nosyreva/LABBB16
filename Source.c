#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_ROWS 30
#define MAX_COLS 30
#define MODE_MANUAL 1
#define MODE_RANDOM 2
#define RAND_MIN -50
#define RAND_MAX_VAL 50

void print_matrix(int a[][MAX_COLS], int n, int m);
void sort_rows_ascending(int a[][MAX_COLS], int n, int m);

int main(void) {
    int a[MAX_ROWS][MAX_COLS];
    int n;
    int m;
    int mode;
    int i;
    int j;

    setlocale(LC_CTYPE, "RUS");

    printf("Вариант 10. Сортировка элементов каждой строки матрицы по возрастанию\n\n");

    printf("Введите количество строк n (от 1 до %d): ", MAX_ROWS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_ROWS) {
        printf("Ошибка: некорректное количество строк.\n");
        return 1;
    }

    printf("Введите количество столбцов m (от 1 до %d): ", MAX_COLS);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX_COLS) {
        printf("Ошибка: некорректное количество столбцов.\n");
        return 1;
    }

    printf("\nВыберите способ заполнения матрицы:\n");
    printf("%d - ввод с клавиатуры\n", MODE_MANUAL);
    printf("%d - заполнение случайными числами\n", MODE_RANDOM);
    printf("Ваш выбор: ");
    if (scanf("%d", &mode) != 1 || (mode != MODE_MANUAL && mode != MODE_RANDOM)) {
        printf("Ошибка: некорректный способ заполнения.\n");
        return 1;
    }

    if (mode == MODE_MANUAL) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                printf("A[%d][%d] = ", i, j);
                if (scanf("%d", &a[i][j]) != 1) {
                    printf("Ошибка ввода элемента матрицы.\n");
                    return 1;
                }
            }
        }
    }
    else {
        srand((unsigned int)time(NULL));
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                a[i][j] = RAND_MIN + rand() % (RAND_MAX_VAL - RAND_MIN + 1);
            }
        }
    }

    printf("\nИсходная матрица A (%d x %d):\n", n, m);
    print_matrix(a, n, m);

    sort_rows_ascending(a, n, m);

    printf("\nМатрица A после сортировки строк по возрастанию:\n");
    print_matrix(a, n, m);

    return 0;
}

void print_matrix(int a[][MAX_COLS], int n, int m) {
    int i;
    int j;

    printf("      ");
    for (j = 0; j < m; j++) {
        printf("%6d", j);
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("[%2d]  ", i);
        for (j = 0; j < m; j++) {
            printf("%6d", a[i][j]);
        }
        printf("\n");
    }
}

void sort_rows_ascending(int a[][MAX_COLS], int n, int m) {
    int i;
    int j;
    int k;
    int temp;

    for (i = 0; i < n; i++) {
        for (j = 0; j < m - 1; j++) {
            for (k = 0; k < m - 1 - j; k++) {
                if (a[i][k] > a[i][k + 1]) {
                    temp = a[i][k];
                    a[i][k] = a[i][k + 1];
                    a[i][k + 1] = temp;
                }
            }
        }
    }
}