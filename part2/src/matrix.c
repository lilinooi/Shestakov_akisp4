#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "matrix.h"

int32_t *matrix_alloc(size_t n)
{
    if (n == 0 || n > SIZE_MAX / n / sizeof(int32_t)) {
        fprintf(stderr, "Слишком большой размер матрицы\n");
        return NULL;
    }
    int32_t *m = malloc(n * n * sizeof(int32_t));
    if (!m)
        fprintf(stderr, "Не удалось выделить память\n");
    LOG("выделено %llu байт по адресу %p", (unsigned long long)(n * n * sizeof(int32_t)), (void *)m);
    return m;
}

int parse_size(const char *arg, size_t *n)
{
    char line[64];
    if (!arg) {
        printf("Размер матрицы n: ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin))
            return 0;
        arg = line;
    }
    char *end;
    unsigned long long v = strtoull(arg, &end, 10);
    if (end == arg || v == 0 || (*end && *end != '\n' && *end != '\r')) {
        fprintf(stderr, "Размер должен быть натуральным числом\n");
        return 0;
    }
    *n = (size_t)v;
    return 1;
}

int parse_int32(const char *arg, const char *prompt, int32_t *value)
{
    char line[64];
    if (!arg) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin))
            return 0;
        arg = line;
    }
    char *end;
    long long v = strtoll(arg, &end, 10);
    if (end == arg || v < INT32_MIN || v > INT32_MAX) {
        fprintf(stderr, "Нужно целое число от %d до %d\n", INT32_MIN, INT32_MAX);
        return 0;
    }
    *value = (int32_t)v;
    return 1;
}

static uint32_t rand32(void)
{
    return ((uint32_t)rand() << 30) ^ ((uint32_t)rand() << 15) ^ (uint32_t)rand();
}

void matrix_fill_random(int32_t *m, size_t n, int32_t lo, int32_t hi)
{
    uint64_t span = (uint64_t)((int64_t)hi - lo) + 1;
    for (size_t k = 0; k < n * n; k++)
        m[k] = (int32_t)((int64_t)lo + (int64_t)(rand32() % span));
}

int matrix_read_console(int32_t *m, size_t n)
{
    printf("Введите %llu целых чисел (построчно):\n", (unsigned long long)(n * n));
    fflush(stdout);
    for (size_t k = 0; k < n * n; k++)
        if (scanf("%" SCNd32, &m[k]) != 1) {
            fprintf(stderr, "Ошибка ввода элемента %llu\n", (unsigned long long)k);
            return 0;
        }
    return 1;
}

int32_t *matrix_read_file(const char *path, size_t *n)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "Не удалось открыть файл %s\n", path);
        return NULL;
    }
    unsigned long long nn;
    int32_t *m = NULL;
    if (fscanf(f, "%llu", &nn) != 1 || nn == 0) {
        fprintf(stderr, "В начале файла должен быть размер n\n");
    } else if ((m = matrix_alloc((size_t)nn)) != NULL) {
        for (size_t k = 0; k < nn * nn; k++)
            if (fscanf(f, "%" SCNd32, &m[k]) != 1) {
                fprintf(stderr, "В файле не хватает элементов\n");
                free(m);
                m = NULL;
                break;
            }
    }
    fclose(f);
    if (m) {
        *n = (size_t)nn;
        printf("Матрица %llux%llu прочитана из файла %s\n", nn, nn, path);
    }
    return m;
}

void matrix_print(const char *title, const int32_t *m, size_t n)
{
    int w = 1;
    char tmp[16];
    for (size_t k = 0; k < n * n; k++) {
        int len = snprintf(tmp, sizeof tmp, "%" PRId32, m[k]);
        if (len > w)
            w = len;
    }
    printf("%s (%llux%llu):\n", title, (unsigned long long)n, (unsigned long long)n);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++)
            printf("%*" PRId32 " ", w, m[i * n + j]);
        putchar('\n');
    }
}
