#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX_N 100
#define MAX_M 100

// сумма элементов одного столбца
int column_sum(int a[][MAX_M], int n, int j)
{
    int i;
    int sum = 0;

    for (i = 0; i < n; i++)
    {
        sum = sum + a[i][j];
    }

    return sum;
}

// суммы столбцов левой половины
void left_sums(int a[][MAX_M], int n, int m)
{
    int j;

    printf("\nСуммы столбцов левой половины:\n");

    for (j = 0; j < m / 2; j++)
    {
        printf("Столбец %d: %d\n", j + 1, column_sum(a, n, j));
    }
}

// суммы чётных столбцов правой половины
void right_sums(int a[][MAX_M], int n, int m)
{
    int j;

    printf("\nСуммы чётных столбцов правой половины:\n");

    for (j = m / 2 + 1; j < m; j = j + 2)
    {
        printf("Столбец %d: %d\n", j + 1, column_sum(a, n, j));
    }
}

int main()
{
    int a[MAX_N][MAX_M];
    int n, m;
    int i, j;

    setlocale(LC_ALL, "Russian");

    printf("Введите число строк N: ");
    scanf("%d", &n);

    printf("Введите число столбцов M (кратно 4): ");
    scanf("%d", &m);

    if (n < 1 || n > MAX_N || m < 4 || m > MAX_M || m % 4 != 0)
    {
        printf("Ошибка: неверные размеры матрицы.\n");
        return 1;
    }

    printf("\nВведите матрицу:\n");

    for (i = 0; i < n; i++)
    {
        printf("Строка %d: ", i + 1);

        for (j = 0; j < m; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }

    printf("\nИсходная матрица:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%5d", a[i][j]);
        }

        printf("\n");
    }

    left_sums(a, n, m);
    right_sums(a, n, m);

    return 0;
}
