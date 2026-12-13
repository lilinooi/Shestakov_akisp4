#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix.h"

#if defined(PLATFORM_WINDOWS)
#include <windows.h>
#define PLATFORM_NAME "Windows"
#else
#define PLATFORM_NAME "Linux/Unix"
#endif

#if defined(INPUT_file)
#define INPUT_NAME "file"
#elif defined(INPUT_console)
#define INPUT_NAME "console"
#else
#ifndef INPUT_random
#define INPUT_random
#endif
#define INPUT_NAME "random"
#endif

#ifndef ASM_SYNTAX
#define ASM_SYNTAX "intel"
#endif
#ifndef DATA_FILE
#define DATA_FILE "data/matrix.txt"
#endif

int main(int argc, char **argv)
{
#if defined(PLATFORM_WINDOWS)
    SetConsoleOutputCP(CP_UTF8);
#endif
    LOG("платформа: %s, ввод: %s, ассемблер: %s", PLATFORM_NAME, INPUT_NAME, ASM_SYNTAX);

    size_t n;
    int32_t *src;

#if defined(INPUT_file)
    src = matrix_read_file(argc > 1 ? argv[1] : DATA_FILE, &n);
    if (!src)
        return 1;
#else
    if (!parse_size(argc > 1 ? argv[1] : NULL, &n))
        return 1;
    src = matrix_alloc(n);
    if (!src)
        return 1;
#if defined(INPUT_console)
    if (!matrix_read_console(src, n)) {
        free(src);
        return 1;
    }
#else
    int32_t lo, hi;
    if (!parse_int32(argc > 2 ? argv[2] : NULL, "Минимальное значение: ", &lo) ||
        !parse_int32(argc > 3 ? argv[3] : NULL, "Максимальное значение: ", &hi)) {
        free(src);
        return 1;
    }
    if (lo > hi) {
        int32_t t = lo; lo = hi; hi = t;
    }
    unsigned seed = (unsigned)time(NULL);
    srand(seed);
    LOG("seed = %u", seed);
    printf("Диапазон случайных чисел: [%d; %d]\n", lo, hi);
    matrix_fill_random(src, n, lo, hi);
#endif
#endif

    int32_t *dst = matrix_alloc(n);
    if (!dst) {
        free(src);
        return 1;
    }

    matrix_print("Исходная матрица", src, n);

#if DEBUG
    clock_t t0 = clock();
#endif
    rotate_cw(src, dst, n);
#if DEBUG
    LOG("rotate_cw выполнена за %.3f мс", 1000.0 * (double)(clock() - t0) / CLOCKS_PER_SEC);
#endif

    matrix_print("Матрица после поворота по часовой стрелке", dst, n);

    free(src);
    free(dst);
    return 0;
}
