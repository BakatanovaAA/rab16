// Вариант 2. Сгенерировать три массива со случайными вещественными числами a, b, c,
// количество элементов случайно в интервале от 10 до 50. Реализовать функцию, которая
// возвращает новый массив d, в котором чередуются числа всех трех последовательностей:
// d0 = a0, d1 = b0, d2 = c0, d3 = c1, d4 = b1, d5 = a1, d6 = a2 и т.д.
// Все 4 массива вывести на экран.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

double* rand_mas(int size);
int put_elements(double* ptr_array, int size);
double* mix(double* a, int n, double* b, int m, double* c, int l);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    double* a;
    double* b;
    double* c;
    double* d = NULL;
    int n, m, l;

    n = rand() % 41 + 10;
    m = rand() % 41 + 10;
    l = rand() % 41 + 10;
    a = rand_mas(n);
    b = rand_mas(m);
    c = rand_mas(l);
    if (a != NULL && b != NULL && c != NULL)
        d = mix(a, n, b, m, c, l);

    if (d == NULL) puts("error");
    else
    {
        printf("Массив a, элементов: %d\n", n);
        put_elements(a, n);
        printf("Массив b, элементов: %d\n", m);
        put_elements(b, m);
        printf("Массив c, элементов: %d\n", l);
        put_elements(c, l);
        printf("Массив d, элементов: %d\n", n + m + l);
        put_elements(d, n + m + l);
    }

    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}

double* rand_mas(int size)
{
    double* ptr_array;
    int i;
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array != NULL)
        for (i = 0; i < size; i++)
            ptr_array[i] = (double)rand() / RAND_MAX * 2 - 1;
    return ptr_array;
}

int put_elements(double* ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
        printf("%8.3lf", ptr_array[i]);
    printf("\n\n");
    return size;
}

double* mix(double* a, int n, double* b, int m, double* c, int l)
{
    double* d;
    int i, k = 0;
    d = (double*)malloc((n + m + l) * sizeof(double));
    if (d != NULL)
        for (i = 0; i < n || i < m || i < l; i++)
            if (i % 2 == 0)
            {
                if (i < n) d[k++] = a[i];
                if (i < m) d[k++] = b[i];
                if (i < l) d[k++] = c[i];
            }
            else
            {
                if (i < l) d[k++] = c[i];
                if (i < m) d[k++] = b[i];
                if (i < n) d[k++] = a[i];
            }
    return d;
}
