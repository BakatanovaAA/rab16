#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double* rand_elements(double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, int k);
double* insert(double* ptr_arr, int* size, int index, double num);
double* insert_k(double* ptr_arr, int* size, int k, double num);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));
    double* ptr_array;
    double* ptr_new;
    int size, k;

    printf("Задание 1\n");
    printf("Введите размер массива > ");
    scanf("%d", &size);
    if (size < 2)
    {
        printf("Ошибка: размер от 2\n");
        return 0;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL)
    {
        puts("error");
        return -1;
    }
    full_elements(ptr_array, size);
    ptr_new = calc_elements(ptr_array, size);
    if (ptr_new == NULL)
    {
        puts("error");
        free(ptr_array);
        return -1;
    }
    printf("Исходный массив:\n");
    put_elements(ptr_array, size);
    printf("Новый массив:\n");
    put_elements(ptr_new, size);
    free(ptr_new);

    printf("\nЗадание 2\n");
    rand_elements(ptr_array, size);
    printf("Случайные числа от -1 до 1:\n");
    put_elements(ptr_array, size);

    printf("Введите k: ");
    scanf("%d", &k);
    if (k < 1) printf("Ошибка: k от 1\n");
    else
    {
        size = delete_k(ptr_array, size, k);
        printf("После удаления каждого %d-го элемента:\n", k);
        put_elements(ptr_array, size);

        ptr_array = insert_k(ptr_array, &size, k, -999);
        printf("После вставки -999 после каждого %d-го элемента:\n", k);
        put_elements(ptr_array, size);
    }

    free(ptr_array);
    return 0;
}

double* full_elements(double* ptr_array, int size)
{
    double a = 0.1, b = 2.1, h, x;
    int i;
    h = (b - a) / (size - 1);
    for (i = 0; i < size; i++)
    {
        x = a + i * h;
        ptr_array[i] = x * x + sin(5 * x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size)
{
    double* ptr_new;
    int i;
    ptr_new = (double*)malloc(size * sizeof(double));
    if (ptr_new != NULL)
        for (i = 0; i < size; i++)
            ptr_new[i] = ptr_array[i] * 2;
    return ptr_new;
}

int put_elements(double* ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
        printf("a[%d] = %.3lf\n", i, ptr_array[i]);
    return size;
}

double* rand_elements(double* ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
        ptr_array[i] = (double)rand() / RAND_MAX * 2 - 1;
    return ptr_array;
}

int delete_k(double* ptr_arr, int size, int k)
{
    int i, n = 0;
    for (i = 0; i < size; i++)
        if ((i + 1) % k != 0)
        {
            ptr_arr[n] = ptr_arr[i];
            n++;
        }
    return n;
}

double* insert(double* ptr_arr, int* size, int index, double num)
{
    int i;
    double* ptr_n;
    ptr_n = (double*)realloc(ptr_arr, (*size + 1) * sizeof(double));
    if (ptr_n != NULL)
    {
        ptr_arr = ptr_n;
        for (i = *size; i > index; i--)
            ptr_arr[i] = ptr_arr[i - 1];
        ptr_arr[index] = num;
        (*size)++;
    }
    return ptr_arr;
}

double* insert_k(double* ptr_arr, int* size, int k, double num)
{
    int i;
    for (i = k; i <= *size; i += k + 1)
        ptr_arr = insert(ptr_arr, size, i, num);
    return ptr_arr;
}
