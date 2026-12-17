#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

/* в Windows подключается windows.h, чтобы настроить кодовую страницу
   консоли и русские буквы выводились правильно */
#ifdef _WIN32
#include <windows.h>
#endif

/* предельные размеры матрицы */
#define MAX_SIZE 100
/* наименьшее допустимое число столбцов */
#define MIN_M 4
/* границы случайных чисел */
#define RAND_FROM -99
#define RAND_TO 99

/* коды результата функции read_int */
#define READ_OK 1       /* число прочитано */
#define READ_ERROR 0    /* введено не число */
#define READ_EOF -1     /* конец ввода */

/* ------------------------- служебные функции ------------------------- */

/* горизонтальная линия на всю ширину экрана */
void print_line(void)
{
    printf("------------------------------------------------------------\n");
}

/* приветственное сообщение: тема работы, автор и возможности программы */
void print_welcome(void)
{
    print_line();
    printf("  КУРСОВОЙ ПРОЕКТ\n");
    printf("  по дисциплине «Основы программирования и алгоритмизации»\n");
    printf("  Тема: обработка матрицы A[N, M] с выделением\n");
    printf("  двух вертикальных половин\n");
    print_line();
    printf("  Студент: А.А. Рубцов, группа БОТИ-262\n");
    printf("  Программа определяет суммы элементов каждого столбца\n");
    printf("  левой половины матрицы и суммы элементов каждого чётного\n");
    printf("  столбца её правой половины.\n");
    print_line();
}

/* главное меню */
void print_menu(void)
{
    print_line();
    printf("МЕНЮ\n");
    printf("  1 - ввести матрицу вручную\n");
    printf("  2 - заполнить матрицу случайными числами\n");
    printf("  0 - завершить работу\n");
    print_line();
}

/* меню вывода результатов */
void print_output_menu(void)
{
    print_line();
    printf("ЧТО ВЫВЕСТИ НА ЭКРАН?\n");
    printf("  1 - исходную матрицу\n");
    printf("  2 - результаты обработки\n");
    printf("  3 - и матрицу, и результаты\n");
    printf("  0 - вернуться в главное меню\n");
    print_line();
}

/* чтение одного целого числа.
   Возвращает READ_OK, READ_ERROR или READ_EOF.
   Остаток строки всегда дочитывается, поэтому после неверного ввода
   программа работает дальше и не зацикливается. */
int read_int(const char *prompt, int *value)
{
    int result;
    int ch;

    printf("%s", prompt);
    fflush(stdout);

    result = scanf("%d", value);
    if (result == EOF)
    {
        return READ_EOF;
    }

    if (result != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
        return READ_ERROR;
    }

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    return READ_OK;
}

/* ------------------------- работа с матрицей ------------------------- */

/* освобождение памяти, занятой матрицей */
void free_matrix(int **a, int n)
{
    int i;

    if (a == NULL)
    {
        return;
    }

    for (i = 0; i < n; i++)
    {
        free(a[i]);
    }

    free(a);
}

/* создание матрицы n x m в динамической памяти.
   Возвращает указатель на матрицу или NULL, если память не выделилась. */
int **create_matrix(int n, int m)
{
    int **a;
    int i;

    a = (int **)malloc(n * sizeof(int *));
    if (a == NULL)
    {
        return NULL;
    }

    for (i = 0; i < n; i++)
    {
        a[i] = (int *)calloc(m, sizeof(int));
        if (a[i] == NULL)
        {
            free_matrix(a, i);
            return NULL;
        }
    }

    return a;
}

/* проверка размеров матрицы: n от 1 до MAX_SIZE, m от MIN_M до MAX_SIZE
   и m кратно четырём */
int sizes_ok(int n, int m)
{
    if (n < 1 || n > MAX_SIZE)
    {
        return 0;
    }

    if (m < MIN_M || m > MAX_SIZE || m % 4 != 0)
    {
        return 0;
    }

    return 1;
}

/* ручное заполнение матрицы с клавиатуры.
   Возвращает 1, если матрица заполнена, и 0, если ввод прерван. */
int fill_manual(int **a, int n, int m)
{
    int i, j;
    int value;
    int result;

    printf("\nВведите элементы матрицы по строкам:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            while (1)
            {
                char prompt[50];
                sprintf(prompt, "a[%d][%d] = ", i + 1, j + 1);

                result = read_int(prompt, &value);
                if (result == READ_EOF)
                {
                    printf("\nВвод прерван.\n");
                    return 0;
                }

                if (result == READ_OK)
                {
                    break;
                }

                printf("Ошибка: нужно ввести целое число. Повторите ввод.\n");
            }

            a[i][j] = value;
        }
    }

    return 1;
}

/* заполнение матрицы случайными числами от RAND_FROM до RAND_TO */
void fill_random(int **a, int n, int m)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            a[i][j] = RAND_FROM + rand() % (RAND_TO - RAND_FROM + 1);
        }
    }

    printf("\nМатрица заполнена случайными числами от %d до %d.\n",
        RAND_FROM, RAND_TO);
}

/* вывод матрицы на экран. Вертикальной чертой показана граница половин. */
void print_matrix(int **a, int n, int m)
{
    int i, j;

    printf("\nМатрица %d x %d:\n", n, m);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            printf("%5d", a[i][j]);

            if (j == m / 2 - 1)
            {
                printf(" |");
            }
        }

        printf("\n");
    }
}

/* ------------------------- обработка матрицы ------------------------- */

/* сумма элементов одного столбца с номером j */
int column_sum(int **a, int n, int j)
{
    int i;
    int sum = 0;

    for (i = 0; i < n; i++)
    {
        sum = sum + a[i][j];
    }

    return sum;
}

/* суммы столбцов левой половины */
void print_left_sums(int **a, int n, int m)
{
    int j;

    for (j = 0; j < m / 2; j++)
    {
        printf("  Столбец %3d: %6d\n", j + 1, column_sum(a, n, j));
    }
}

/* суммы чётных столбцов правой половины */
void print_right_sums(int **a, int n, int m)
{
    int j;

    for (j = m / 2 + 1; j < m; j = j + 2)
    {
        printf("  Столбец %3d: %6d\n", j + 1, column_sum(a, n, j));
    }
}

/* вывод результатов с комментариями */
void print_results(int **a, int n, int m)
{
    print_line();
    printf("РЕЗУЛЬТАТЫ ОБРАБОТКИ МАТРИЦЫ %d x %d\n", n, m);
    print_line();

    printf("\nЛевая половина: столбцы с 1-го по %d-й.\n", m / 2);
    printf("Суммы элементов всех столбцов левой половины:\n");
    print_left_sums(a, n, m);

    printf("\nПравая половина: столбцы с %d-го по %d-й.\n", m / 2 + 1, m);
    printf("Суммы элементов чётных столбцов правой половины:\n");
    print_right_sums(a, n, m);

    printf("\nВыведено сумм: %d слева и %d справа, всего %d.\n",
        m / 2, m / 4, m / 2 + m / 4);
}

/* ------------------------- главная функция ------------------------- */

int main(void)
{
    int **a = NULL;
    int n = 0, m = 0;
    int item;
    int result;
    int filling;

    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    srand((unsigned)time(NULL));

    print_welcome();

    while (1)
    {
        print_menu();
        result = read_int("Выберите пункт меню: ", &item);

        if (result == READ_EOF)
        {
            printf("\nКонец ввода. Работа программы завершена.\n");
            break;
        }

        if (result == READ_ERROR)
        {
            printf("\nОшибка: нужно ввести целое число.\n");
            continue;
        }

        if (item == 0)
        {
            printf("\nРабота программы завершена.\n");
            break;
        }

        if (item != 1 && item != 2)
        {
            printf("\nОшибка: такого пункта меню нет.\n");
            continue;
        }

        /* ввод размеров матрицы */
        printf("\n");
        if (read_int("Введите число строк N: ", &n) != READ_OK)
        {
            printf("Ошибка: нужно ввести целое число.\n");
            continue;
        }

        if (read_int("Введите число столбцов M: ", &m) != READ_OK)
        {
            printf("Ошибка: нужно ввести целое число.\n");
            continue;
        }

        if (sizes_ok(n, m) == 0)
        {
            printf("\nОшибка: неверные размеры матрицы.\n");
            printf("N должно быть от 1 до %d, M — от %d до %d и кратно 4.\n",
                MAX_SIZE, MIN_M, MAX_SIZE);
            continue;
        }

        /* создание матрицы в динамической памяти */
        a = create_matrix(n, m);
        if (a == NULL)
        {
            printf("\nОшибка: не удалось выделить память под матрицу.\n");
            continue;
        }

        /* заполнение матрицы выбранным способом */
        if (item == 1)
        {
            filling = fill_manual(a, n, m);
        }
        else
        {
            fill_random(a, n, m);
            filling = 1;
        }

        if (filling == 0)
        {
            free_matrix(a, n);
            a = NULL;
            continue;
        }

        /* вывод результата по выбору пользователя */
        while (1)
        {
            print_output_menu();
            result = read_int("Выберите пункт меню: ", &item);

            if (result == READ_EOF)
            {
                printf("\nКонец ввода. Работа программы завершена.\n");
                free_matrix(a, n);
                return 0;
            }

            if (result == READ_ERROR)
            {
                printf("\nОшибка: нужно ввести целое число.\n");
                continue;
            }

            if (item == 0)
            {
                break;
            }

            if (item == 1)
            {
                print_matrix(a, n, m);
            }
            else if (item == 2)
            {
                print_results(a, n, m);
            }
            else if (item == 3)
            {
                print_matrix(a, n, m);
                print_results(a, n, m);
            }
            else
            {
                printf("\nОшибка: такого пункта меню нет.\n");
            }
        }

        /* матрица больше не нужна — память освобождается */
        free_matrix(a, n);
        a = NULL;
    }

    return 0;
}
