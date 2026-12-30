#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdint.h>
#include <wchar.h>

static uintptr_t address(const void* p) { return (uintptr_t)p; }

static void show_step(const char* name, const void* p, const void* next,
    double value)
{
    printf("%-18s шаг = %llu байт, следующее значение = %.3f\n", name,
        (unsigned long long)(address(next) - address(p)), value);
}

static void bytes(const char* name, const void* data, size_t count)
{
    const unsigned char* p = (const unsigned char*)data;
    size_t i;
    printf("%-8s: ", name);
    for (i = 0; i < count; ++i) printf("%02X ", (unsigned)p[i]);
    putchar('\n');
}

static size_t type_bytes(const void* first, const void* second)
{
    return (size_t)(address(second) - address(first));
}

int main(void)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    /* Задание 1 */
    puts("Задание 1. Размер указателей");
    printf("char*: %llu, int*: %llu, double*: %llu байт\n\n",
        (unsigned long long)sizeof(char*),
        (unsigned long long)sizeof(int*),
        (unsigned long long)sizeof(double*));

    /* Задание 2 */
    puts("Задание 2. Два указателя на одну переменную");
    float pi = 3.14159f;
    float* p1 = &pi, * p2 = &pi;
    printf("p1=%p, *p1=%g\np2=%p, *p2=%g\n\n",
        (void*)p1, (double)*p1, (void*)p2, (double)*p2);

    /* Задание 3 */
    puts("Задание 3. Шаг указателя равен размеру его типа");
    int ai[] = { 5, 6 };
    double ad[] = { 5.0, 6.0 };
    char ac[] = { 'A', 'B' };
    long double ald[] = { 5.0L, 6.0L };
    unsigned short aus[] = { 5, 6 };
    _Bool ab[] = { 0, 1 };
    show_step("int", &ai[0], &ai[1], ai[1]);
    show_step("double", &ad[0], &ad[1], ad[1]);
    show_step("char", &ac[0], &ac[1], ac[1]);
    show_step("long double", &ald[0], &ald[1], (double)ald[1]);
    show_step("unsigned short", &aus[0], &aus[1], aus[1]);
    show_step("_Bool", &ab[0], &ab[1], ab[1]);
    puts("");

    /* Задание 4 */
    puts("Задание 4. Перемещение по массиву");
    float array[10] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f,
                       6.6f, 7.7f, 8.8f, 9.9f, 10.0f };
    float* ptr_a = array;
    printf("array=%p, &array[0]=%p, &array=%p\n",
        (void*)array, (void*)&array[0], (void*)&array);
    printf("начало: %p -> %.1f\n", (void*)ptr_a, *ptr_a);
    ++ptr_a;
    printf("ptr_a++: %p -> %.1f\n", (void*)ptr_a, *ptr_a);
    ptr_a += 4;
    printf("ptr_a+4: %p -> %.1f\n", (void*)ptr_a, *ptr_a);
    printf("ptr_a-2: %p -> %.1f\n", (void*)(ptr_a - 2), *(ptr_a - 2));
    printf("проход с шагом 2: ");
    for (ptr_a = array; ptr_a < array + 10; ptr_a += 2)
        printf("%.1f ", *ptr_a);
    printf("\nобратный проход: ");
    for (ptr_a = array + 10; ptr_a > array; ) {
        --ptr_a;
        printf("%.1f ", *ptr_a);
    }
    puts("\n");

    /* Задание 5 */
    puts("Задание 5. Байтовое представление и порядок байтов");
    unsigned int endian_test = 1;
    puts(*(unsigned char*)&endian_test == 1
        ? "Порядок байтов: little-endian"
        : "Порядок байтов: big-endian");
    int vi = 12345;
    float vf = 12345.0f;
    double vd = 12345.0;
    bytes("int", &vi, sizeof vi);
    bytes("float", &vf, sizeof vf);
    bytes("double", &vd, sizeof vd);
    puts("");

    /* Домашнее задание: размеры вычисляются по разности адресов элементов. */
    puts("Домашнее задание. Размеры типов без sizeof и limits.h/float.h");
    char t_char[2]; short int t_short[2]; unsigned short int t_ushort[2];
    int t_int[2]; unsigned char t_uchar[2]; wchar_t t_wchar[2];
    long long int t_ll[2]; size_t t_size[2]; float t_float[2];
    double t_double[2]; signed int t_sint[2];
    printf("char               %zu\n", type_bytes(&t_char[0], &t_char[1]));
    printf("short int          %zu\n", type_bytes(&t_short[0], &t_short[1]));
    printf("unsigned short int %zu\n", type_bytes(&t_ushort[0], &t_ushort[1]));
    printf("int                %zu\n", type_bytes(&t_int[0], &t_int[1]));
    printf("unsigned char      %zu\n", type_bytes(&t_uchar[0], &t_uchar[1]));
    printf("wchar_t            %zu\n", type_bytes(&t_wchar[0], &t_wchar[1]));
    printf("long long int      %zu\n", type_bytes(&t_ll[0], &t_ll[1]));
    printf("size_t             %zu\n", type_bytes(&t_size[0], &t_size[1]));
    printf("float              %zu\n", type_bytes(&t_float[0], &t_float[1]));
    printf("double             %zu\n", type_bytes(&t_double[0], &t_double[1]));
    printf("signed int         %zu\n", type_bytes(&t_sint[0], &t_sint[1]));

    return 0;
}
